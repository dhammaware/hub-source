# DhammaWare Hub

Cổng của hệ sinh thái DhammaWare trên máy người dùng. Hub là ứng dụng riêng, có bộ cài và mục gỡ cài riêng; không thuộc sản phẩm nào.

Trạng thái: khởi tạo. Chưa có mã chạy được.

## Vai trò

- Cửa vào: mở mọi thành viên từ một chỗ, biết thành viên nào đã cài.
- Cầu nối: dùng chung mã bài, đoạn, mục từ theo đặc tả dữ liệu chung của DhammaWare.
- Theo dõi phiên bản cập nhật của các thành viên.
- Hiện trạng thái của thành viên trên khay (bộ gõ của DhammaKey, mức sức khoẻ của Sampajañña).

Không tài khoản, không thu dữ liệu, không quảng cáo.

## Quy ước thành viên

Quy ước này khớp với mã đã có trong `dhammaware/sampajanna-source` (03/12/2026). Thành viên là nguồn chuẩn của nội dung; Hub chỉ đọc.

### Tờ khai `members/<mã>.json`

Thư mục chung của hệ: Windows `%ProgramData%\DhammaWare\members`, macOS `/Library/Application Support/DhammaWare/members`, Linux `/usr/share/dhammaware/members`. Bộ cài ghi khi cài, xoá khi gỡ.

```json
{
  "ma": "sampajanna",
  "ten": "Sampajañña",
  "mo_ta": "Sức khoẻ máy",
  "phien_ban": "0.1.0",
  "bieu_tuong": "sampajanna",
  "trang_thai": "trang-thai/sampajanna.json",
  "lenh": {
    "tong-quan": ["<đường dẫn exe>", "--trang", "tong-quan"],
    "ung-dung": ["<đường dẫn exe>", "--trang", "ung-dung"]
  }
}
```

- `ma`: ASCII, chữ thường, không dấu. Tên tệp phải trùng với `ma`.
- `lenh`: mỗi mục là một mảng lệnh Hub chạy khi người dùng bấm. Tên mục do thành viên đặt.

### Trạng thái `trang-thai/<mã>.json`

Ghi ở thư mục trạng thái của **người dùng**, không ở thư mục chung (Hub chạy theo từng người dùng):
- Windows: `%LOCALAPPDATA%\DhammaWare\trang-thai`
- macOS: `~/Library/Application Support/DhammaWare/trang-thai`
- Linux: `$XDG_STATE_HOME/dhammaware/trang-thai` (mặc định `~/.local/state/dhammaware/trang-thai`)

Nội dung: `{"ma", "muc", "loi", "gio"}`. Chỉ ghi khi mức hoặc câu thay đổi. Mức của Sampajañña: `tot`, `can-xem`, `nong`. Mức bộ gõ của DhammaKey: vi, pa, en, xung-đột (chờ thành viên này khai báo cùng định dạng).

### Phát hiện Hub

Bộ cài thành viên kiểm Hub trước khi cài:
- Windows: `Program Files\DhammaWare\Hub\DhammaWareHub.exe`
- macOS: `/Applications/DhammaWare Hub.app`
- Linux: `/usr/bin/dhammaware-hub`

Có Hub thì không cài lại. Chưa có và là lần cài đầu của DhammaKey thì cài kèm (tuỳ chọn đã duyệt 03/12). Gỡ thành viên không gỡ Hub.

### Các quy tắc khác

1. Mỗi thành viên chạy đủ khi không có Hub.
2. Phiên bản nằm trong tờ khai; kiểm cập nhật theo manifest dhammaware.org, mã băm theo DW-TRUST-001.
3. Mã dùng chung theo đặc tả dữ liệu chung của DhammaWare.
4. Tên gói theo mã thành viên: `dhammakey-*`, `sampajanna-*`, `dhammapatha-*`, `dhammasadda-*`.

## Cách ghi tên thành viên

Mỗi thành viên chỉ ghi ngắn gọn tên mình là thành viên của DhammaWare, ví dụ: "Sampajañña™ là thành viên của DhammaWare." Không kể thêm mô tả dài dòng. Phía dưới là dòng bản quyền.

Tên sản phẩm có dấu ™ khi ghi trong văn bản công khai (Sampajañña™). Quy ước này áp dụng cho mọi thành viên sau này.

## Thành viên

| Mã | Tên | Nền | Trạng thái |
|---|---|---|---|
| `dhammakey` | DhammaKey | Windows, macOS, Linux | Đang dùng; tờ khai chờ bản dựng có ghi |
| `sampajanna` | Sampajañña™ | Windows, macOS (Linux chỉ thử CI) | Có lõi tờ khai và trạng thái; bộ cài chờ duyệt |
