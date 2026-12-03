# DhammaWare Hub

Cổng của hệ sinh thái DhammaWare trên máy người dùng. Hub là ứng dụng riêng, có bộ cài và mục gỡ cài riêng; không thuộc sản phẩm nào.

Trạng thái: khởi tạo. Chưa có mã chạy được.

## Vai trò

- Cửa vào: mở mọi thành viên từ một chỗ, biết thành viên nào đã cài.
- Cầu nối: dùng chung mã bài, đoạn, mục từ theo đặc tả dữ liệu chung của DhammaWare.
- Theo dõi phiên bản cập nhật của các thành viên.
- Hiện trạng thái bộ gõ của DhammaKey trên khay.

Không tài khoản, không thu dữ liệu, không quảng cáo.

## Quy ước thành viên (theo lộ trình đã duyệt 03/12/2026)

1. Tờ khai `<mã>.json` trong thư mục chung của hệ (Windows `ProgramData\DhammaWare\members`, macOS `/Library/Application Support/DhammaWare/members`, Linux `/usr/share/dhammaware/members`). Thành viên ghi khi cài, xoá khi gỡ.
2. Trạng thái bộ gõ `trang-thai/<mã>.json`: chế độ (vi, pa, en, xung-đột) và giờ UTC. Ghi khi đổi.
3. Phiên bản nằm trong tờ khai; kiểm cập nhật theo manifest dhammaware.org, mã băm theo DW-TRUST-001.
4. Bộ cài kiểm Hub trước khi cài. Gỡ thành viên không gỡ Hub.
5. Thành viên chạy đủ khi không có Hub.
6. Mã dùng chung theo đặc tả dữ liệu chung của DhammaWare.
7. Tên gói theo mã thành viên: `dhammakey-*`, `dhammapatha-*`, `dhammasadda-*`.

Thành viên hiện có: DhammaKey (mã `dhammakey`). Thành viên mới: chờ Tổng Biên tập xác nhận tên và mã.
