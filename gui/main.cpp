// SPDX-License-Identifier: MIT
// DhammaWare Hub: biểu tượng bánh xe Pháp cam ở khay, menu theo tờ khai thành viên.
#include "hub/members.h"
#include <cmath>
#include "hub/status.h"
#include <QAction>
#include <QApplication>
#include <QDesktopServices>
#include <QFileSystemWatcher>
#include <QLocalServer>
#include <QLocalSocket>
#include <QMenu>
#include <QPainter>
#include <QProcess>
#include <QSystemTrayIcon>
#include <QTimer>
#include <QUrl>
#include <QCoreApplication>
#include <QDir>

namespace {

// Bánh xe Pháp cam, vẽ bằng mã (mẫu biểu tượng Hub đã duyệt).
QIcon wheelIcon(const QString& badge = QString(), const QColor& badgeColor = QColor("#4B1E3F")) {
    QIcon icon;
    for (int sz : {16, 20, 24, 32, 48}) {
        QPixmap pm(sz, sz);
        pm.fill(Qt::transparent);
        QPainter p(&pm);
        p.setRenderHint(QPainter::Antialiasing);
        QPen pen(QColor("#D9763A"), sz * 0.09);
        p.setPen(pen);
        p.setBrush(Qt::NoBrush);
        const double c = sz / 2.0, r = sz * 0.40;
        p.drawEllipse(QPointF(c, c), r, r);
        p.drawEllipse(QPointF(c, c), sz * 0.11, sz * 0.11);
        for (int k = 0; k < 8; ++k) {
            const double a = k * M_PI / 4.0;
            p.drawLine(QPointF(c + sz * 0.13 * std::cos(a), c + sz * 0.13 * std::sin(a)),
                       QPointF(c + r * std::cos(a), c + r * std::sin(a)));
        }
        if (!badge.isEmpty() && sz >= 24) {
            QFont f = p.font();
            f.setBold(true);
            f.setPixelSize(int(sz * 0.36));
            p.setFont(f);
            QRectF box(sz * 0.52, sz * 0.58, sz * 0.46, sz * 0.40);
            p.setPen(Qt::NoPen);
            p.setBrush(badgeColor);
            p.drawRoundedRect(box, 3, 3);
            p.setPen(QColor("#F8F4EE"));
            p.drawText(box, Qt::AlignCenter, badge);
        }
        p.end();
        icon.addPixmap(pm);
    }
    return icon;
}

const char* kHubPage = "https://dhammaware.org/";

} // namespace

class HubTray : public QObject {
public:
    explicit HubTray(QObject* parent = nullptr) : QObject(parent) {
        tray_.setIcon(wheelIcon());
        tray_.setToolTip(QStringLiteral("DhammaWare"));
        tray_.setContextMenu(&menu_);
        reload();

        watcher_.addPath(QString::fromStdString(hub::membersDir()));
        connect(&watcher_, &QFileSystemWatcher::directoryChanged, this, &HubTray::reload);
        // Trạng thái đổi thường xuyên hơn tờ khai; hỏi lại mỗi 30 giây.
        connect(&poll_, &QTimer::timeout, this, &HubTray::reload);
        poll_.start(30000);
        tray_.show();
    }

private:
    void reload() {
        menu_.clear();
        auto* head = menu_.addAction(wheelIcon(), QStringLiteral("DhammaWare"));
        head->setEnabled(false);
        menu_.addSeparator();

        const std::string statusPath = hub::statusDir();
        std::optional<hub::Status> bo_go;   // trạng thái bộ gõ của DhammaKey, nếu có
        for (const auto& m : hub::scanMembers(hub::membersDir())) {
            if (m.ma == "dhammakey") {
                if (auto st = hub::readStatus(statusPath, m.ma)) bo_go = st;
            }
            if (m.lenh.empty()) {
                auto* a = menu_.addAction(QString::fromUtf8(m.ten.c_str()));
                connect(a, &QAction::triggered, this, [] { QDesktopServices::openUrl(QUrl(kHubPage)); });
                continue;
            }
            for (const auto& [name, argv] : m.lenh) {
                QString label = QString::fromUtf8(m.ten.c_str());
                if (m.lenh.size() > 1) label += QStringLiteral(" · ") + QString::fromStdString(name);
                auto* a = menu_.addAction(label);
                const QString exe = QString::fromUtf8(argv.front().c_str());
                QStringList args;
                for (size_t i = 1; i < argv.size(); ++i) args << QString::fromUtf8(argv[i].c_str());
                connect(a, &QAction::triggered, this, [exe, args] { QProcess::startDetached(exe, args); });
            }
        }

        // Biểu tượng khay: bánh xe; nếu DhammaKey đang báo chế độ gõ thì ghi chữ đó lên.
        if (bo_go) {
            const QString muc = QString::fromStdString(bo_go->muc);
            if (muc == "vi") tray_.setIcon(wheelIcon(QStringLiteral("Vi")));
            else if (muc == "pa") tray_.setIcon(wheelIcon(QStringLiteral("Pā"), QColor("#6b4a2b")));
            else if (muc == "en") tray_.setIcon(wheelIcon(QStringLiteral("EN"), QColor("#3f4a55")));
            else if (muc == "xung-dot") tray_.setIcon(wheelIcon(QStringLiteral("Vi"), QColor("#B3261E")));
            else tray_.setIcon(wheelIcon());
        } else {
            tray_.setIcon(wheelIcon());
        }

        menu_.addSeparator();
        auto* about = menu_.addAction(QStringLiteral("Về DhammaWare"));
        connect(about, &QAction::triggered, this, [] { QDesktopServices::openUrl(QUrl(kHubPage)); });
        auto* hide = menu_.addAction(QStringLiteral("Ẩn biểu tượng Hub"));
        connect(hide, &QAction::triggered, this, [] { QCoreApplication::quit(); });
    }

    QSystemTrayIcon tray_;
    QMenu menu_;
    QFileSystemWatcher watcher_;
    QTimer poll_;
};

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setQuitOnLastWindowClosed(false);
    app.setApplicationName(QStringLiteral("DhammaWare Hub"));

    // Một bản duy nhất: nếu đã có bản chạy thì thoát ngay.
    const QString sock = QStringLiteral("dhammaware-hub-%1").arg(qEnvironmentVariable("USER", qEnvironmentVariable("USERNAME", "user")));
    QLocalSocket probe;
    probe.connectToServer(sock);
    if (probe.waitForConnected(300)) return 0;
    QLocalServer::removeServer(sock);
    QLocalServer single;
    single.listen(sock);

    if (!QSystemTrayIcon::isSystemTrayAvailable()) return 0;
    HubTray hub;
    return app.exec();
}
