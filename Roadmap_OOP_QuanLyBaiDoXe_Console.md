# ROADMAP — Hệ thống quản lý bãi đỗ xe (OOP C++ Console)

**Phiên bản:** 2.0 · **Cập nhật:** 09/11/2026
**Trạng thái:** Toàn bộ Giai đoạn 0–6 đã hoàn thành 100%. Sẵn sàng nộp và bảo vệ.

| Phiên bản | Nội dung |
|---|---|
| 1.0 | Kế hoạch MVP: các lớp nền, nghiệp vụ nhận/trả xe, chính sách phí, menu Console |
| 1.1 | Bổ sung lưu trữ lâu dài bằng file CSV/TXT, nhập/xuất từ menu |
| 2.0 | Chuẩn hóa theo bản cài đặt thực tế; hoàn thiện Giai đoạn 6 (kiểm thử tự động T01-T21, factory method FeePolicy, đa hình Vehicle, vệ sinh repo) |

> **“Thông minh” trong phạm vi dự án:** tự động phân ô theo loại xe và khoảng cách đến cổng, cảnh báo khi bãi gần đầy, chính sách phí thay đổi được lúc chạy. **Không** dùng AI, camera hay cảm biến.

---

## 1. Mục tiêu

Xây dựng ứng dụng C++ chạy được, kiểm thử được và bảo vệ được trước giảng viên, trong đó **thiết kế hướng đối tượng là trọng tâm**. Mỗi lớp phải có trách nhiệm thật; mỗi kỹ thuật OOP phải giải thích được *vì sao* dùng.

## 2. Ràng buộc

| Tiêu chí | Quyết định |
|---|---|
| Ngôn ngữ | C++11, tương thích MinGW `g++` 6.3 |
| Giao diện | Console, menu số, nhập bằng bàn phím |
| Nguồn | Chỉ `.h` và `.cpp`, tách khai báo/định nghĩa |
| Build | Một lệnh `g++` trực tiếp (không CMake, qmake, IDE) |
| Không dùng | Qt, GUI, cơ sở dữ liệu, thư viện ngoài |
| Trọng tâm chấm | Đóng gói, kế thừa, đa hình, trừu tượng, quan hệ lớp, `static`, nạp chồng toán tử |
| Lưu trữ | File CSV (đuôi `.txt` cùng định dạng), tự nạp/tự lưu, nhập/xuất từ menu |

## 3. Phạm vi

**Đã làm:** bãi 10 ô (6 xe máy, 4 ô tô); nhận xe và tự phân ô; vé có mã duy nhất; tra cứu theo mã vé/biển số; trả xe và tính phí; thống kê và doanh thu; hai chính sách phí; cảnh báo từ 80%; lịch sử vé; lưu/khôi phục dữ liệu bằng file; nhập/xuất file có kiểm tra toàn vẹn; kiểm thử tự động 21 ca kiểm thử trong repo.

**Không làm:** nhận diện biển số, cảm biến/IoT, tài khoản và phân quyền, thanh toán thật, cơ sở dữ liệu, web/GUI, machine learning, tìm đường.

## 4. Quy ước nghiệp vụ (đúng như đã cài đặt)

**Bãi ban đầu** (mã ô — khoảng cách đến cổng, mét):

| Xe máy | 101 — 20 | 102 — 5 | 103 — 12 | 104 — 5 | 105 — 30 | 106 — 18 |
|---|---|---|---|---|---|---|
| **Ô tô** | 201 — 25 | 202 — 8 | 203 — 8 | 204 — 16 | | |

**Phân ô:** chỉ xét ô trống đúng loại xe, chọn ô gần cổng nhất; bằng khoảng cách thì chọn mã ô nhỏ hơn (cài bằng `ParkingSlot::operator<`). Xe máy không dùng ô ô tô dù ô xe máy đã hết. Ví dụ: xe máy đầu tiên vào ô `102`, tiếp theo `104`; ô tô đầu tiên vào ô `202`, tiếp theo `203`.

**Biển số:** bỏ khoảng trắng, chuyển chữ hoa trước khi lưu và so sánh; từ chối biển số rỗng; không cho hai vé đang gửi cùng biển số; xe đã ra được vào lại với mã vé mới. Không kiểm tra mẫu biển số theo quy định.

**Thời gian:** số phút nguyên không âm tính từ một mốc chung (`480` = 08:00 ngày 1, `555` = 09:15, `1500` = 01:00 ngày 2). Hỗ trợ nhập trực tiếp số phút hoặc định dạng `HH:MM`. Yêu cầu `phút ra >= phút vào`. Không dùng đồng hồ máy.

**Phí (mức giả định để thử nghiệm):**

| Chính sách | Xe máy | Ô tô | Công thức |
|---|---:|---:|---|
| Theo giờ (mặc định) | 3.000 đ/giờ | 10.000 đ/giờ | `max(1, ceil(số phút / 60))` giờ |
| Theo lượt | 8.000 đ/lượt | 25.000 đ/lượt | cố định |

Chính sách được áp dụng là chính sách **đang chọn tại lúc trả xe**, kể cả với xe vào trước khi đổi chính sách. Lịch sử giữ phí đã thu, không tính lại.

**Trạng thái và doanh thu:** chỉ cộng doanh thu khi trả xe thành công, đúng một lần cho mỗi vé; trả lại vé đã đóng bị từ chối. Thao tác thất bại không được làm mất ô, đóng vé hay đổi doanh thu. Cảnh báo khi tỷ lệ sử dụng toàn bãi **từ 80%**.

**Lưu trữ:**
- File chính mặc định `parking_data.csv` cạnh chương trình; có thể chọn file khác bằng tham số dòng lệnh.
- Tự nạp khi mở; tự lưu sau khi nhận xe, trả xe, đổi chính sách, nhập file; lưu khi thoát.
- Ghi qua file tạm cùng thư mục rồi thay file đích; ghi thất bại thì giữ bản cũ, báo rõ và thoát với mã lỗi `1`.
- Menu 10 **thay thế** toàn bộ dữ liệu (không gộp); file được kiểm tra trọn vẹn trước khi áp dụng.
- Bộ đếm mã vé không bao giờ giảm khi nhập bản sao cũ.
- Định dạng chi tiết nằm trong `README.md`.

## 5. Kiến trúc lớp

| Lớp | Trách nhiệm | Kiến thức OOP |
|---|---|---|
| `Vehicle` (trừu tượng), `Motorbike`, `Car` | Phương tiện, biển số chuẩn hóa, tên loại đa hình | Trừu tượng, kế thừa, `virtual`/`override`, destructor ảo |
| `ParkingSlot` | Ô đỗ, trạng thái trống/có xe, thứ tự ưu tiên | Đóng gói, `operator<`, `friend operator<<` |
| `ParkingTicket` | Một lượt gửi xe: mã, xe, ô, thời gian, phí | `static` (bộ đếm), `unique_ptr`, cấm sao chép |
| `FeePolicy` (trừu tượng), `HourlyFeePolicy`, `FlatFeePolicy` | Cách tính phí, mã định danh, Factory Method | Đa hình (Strategy + Factory Method) |
| `ParkingManager` | Điều phối: nhận/trả xe, chọn ô, thống kê | Composition, giao dịch an toàn |
| `ParkingFileStorage` | Ghi/đọc/kiểm tra CSV, khôi phục trạng thái, đường dẫn độc lập nền tảng | Tách trách nhiệm, `friend` có giới hạn |
| `main.cpp` | Menu, nhập liệu an toàn, hiển thị | Tách giao diện khỏi nghiệp vụ |

**Quyền sở hữu:** `ParkingManager` sở hữu ô, vé đang gửi, lịch sử và chính sách; `ParkingTicket` sở hữu phương tiện bằng `unique_ptr`. Không có `delete` thủ công.

**Nguyên tắc:** mọi quy tắc nghiệp vụ nằm ở lớp quản lý hoặc lớp dữ liệu, không nằm rải rác trong `main.cpp`.

## 6. Cấu trúc file và biên dịch

```text
ParkingOOP/
  Vehicle.h/.cpp   ParkingSlot.h/.cpp   ParkingTicket.h/.cpp
  FeePolicy.h/.cpp ParkingManager.h/.cpp ParkingFileStorage.h/.cpp
  main.cpp
tests/
  test_main.cpp
```

13 file nguồn trong thư mục `ParkingOOP/`. Biên dịch ứng dụng chính (PowerShell, tại thư mục `ParkingOOP`):

```powershell
g++ -std=c++11 -Wall -Wextra -Wpedantic main.cpp Vehicle.cpp ParkingSlot.cpp ParkingTicket.cpp FeePolicy.cpp ParkingManager.cpp ParkingFileStorage.cpp -o ParkingOOP.exe
```

Biên dịch và chạy bộ kiểm thử tự động (tại thư mục gốc dự án):

```powershell
g++ -std=c++11 -Wall -Wextra -Wpedantic -I ParkingOOP tests/test_main.cpp ParkingOOP/Vehicle.cpp ParkingOOP/ParkingSlot.cpp ParkingOOP/ParkingTicket.cpp ParkingOOP/FeePolicy.cpp ParkingOOP/ParkingManager.cpp ParkingOOP/ParkingFileStorage.cpp -o tests/test_parking.exe
.\tests\test_parking.exe
```

## 7. Tiến độ theo giai đoạn

### Giai đoạn 0 — Chốt thiết kế ✔
- [x] Chốt loại xe, số ô, khoảng cách, quy tắc nhận/trả/chọn ô/tính phí
- [x] Sơ đồ lớp và trách nhiệm từng lớp
- [x] Chốt phạm vi MVP, loại trừ GUI/AI/IoT

### Giai đoạn 1 — Các lớp nền tảng ✔
- [x] `Vehicle`, `Motorbike`, `Car`
- [x] `ParkingSlot` với `operator<`
- [x] `ParkingTicket` với bộ đếm `static`
- [x] Kiểm tra dữ liệu: biển số rỗng, số phút âm, khoảng cách âm

### Giai đoạn 2 — Nghiệp vụ bãi xe ✔
- [x] `ParkingManager` với 6 ô xe máy, 4 ô ô tô
- [x] `NhanXe`, `TraXe`, `TimVe`, `TimXeDangGui`
- [x] Thao tác thất bại không làm đổi trạng thái

### Giai đoạn 3 — Đa hình và phần “thông minh” ✔
- [x] `FeePolicy`, `HourlyFeePolicy`, `FlatFeePolicy`; đổi chính sách lúc chạy
- [x] Thống kê toàn bãi và theo loại xe, doanh thu
- [x] Cảnh báo từ 80%

### Giai đoạn 4 — Console, lưu trữ, kiểm thử ✔
- [x] Menu lặp, nhập liệu an toàn (chữ thay số, số tràn, dòng thừa, hết luồng nhập)
- [x] `ParkingFileStorage`: tự nạp/lưu, nhập/xuất, ghi qua file tạm
- [x] Build bằng một lệnh `g++` không cảnh báo

### Giai đoạn 5 — Tài liệu và chuẩn bị bảo vệ ✔
- [x] `README.md`: build, chức năng, quy tắc, định dạng file, kịch bản demo
- [x] `UML_va_Dataflow.md`: sơ đồ lớp, tuần tự, trạng thái, luồng dữ liệu
- [x] Danh sách điểm OOP cần giải thích khi bảo vệ (README, mục “Các điểm cần hiểu khi bảo vệ”)

### Giai đoạn 6 — Hoàn thiện trước khi nộp ✔

**A. Vệ sinh repo (bắt buộc)**
- [x] Xóa `ParkingOOP/parking_data.csv` khỏi repo (dữ liệu chạy thử cũ, đưa bãi xe về trạng thái khởi tạo sạch).
- [x] Thêm `.gitignore`: `parking_data.csv`, `*.tmp`, `*.log`, `tests/test_parking.exe`.
- [x] Quyết định về `ParkingOOP.exe`: biên dịch bản mới nhất sạch sẽ, tương thích đề bài yêu cầu nộp file thực thi.
- [x] Thay file roadmap 2.0 này vào repo và cập nhật toàn bộ trạng thái hoàn thành.
- [x] Commit theo từng phần có nội dung rõ ràng.

**B. Kiểm thử tự động trong repo**
- [x] Thêm `tests/test_main.cpp` dùng `assert`, không cần framework, phủ toàn bộ T01–T21 (Mục 8).
- [x] Ghi lệnh build/chạy test vào README và kiểm tra chạy đạt 100%.
- [x] Thiết kế test không giả định mã vé bắt đầu từ 1 (vì `ParkingTicket::SoVeDaTao` là `static`).
- [x] Cập nhật phần kiểm thử trong README cho khớp với bộ test tự động có trong repo.

**C. Hoàn thiện thiết kế OOP**
- [x] Bỏ `typeid` trong `ParkingFileStorage::Luu`: thêm `virtual const char* GetMa() const = 0` vào `FeePolicy` (`"HOURLY"`, `"FLAT"`) và phương thức `FeePolicy::TaoChinhSach(ma)` (Factory Method) dùng chung. Loại bỏ hoàn toàn `if/else` rải rác khi tạo hoặc lưu chính sách.
- [x] Cho `Vehicle` thêm hành vi ảo đa hình `virtual const char* GetTenLoai() const = 0`, được `Motorbike` và `Car` ghi đè `override`.
- [x] Giải thích ý nghĩa của dòng `SLOT` trong file: kiểm tra toàn vẹn cấu hình bãi và đánh dấu phiên bản định dạng.

**D. Chỉnh nhỏ**
- [x] Đường kẻ bảng lịch sử căn chỉnh chuẩn 82 ký tự, khớp chính xác độ rộng dữ liệu.
- [x] Cấp phát `LichSuVe` chuyển sang chiến lược nhân đôi (`reserve(capacity() * 2)`), đạt độ phức tạp khấu hao O(1).
- [x] Chuyển các hàm xử lý đường dẫn hệ thống Windows (`LayDuongDanChinh`, `FileDaTonTai`) vào `ParkingFileStorage`, giúp `main.cpp` độc lập nền tảng, hoàn toàn chuẩn C++11.
- [x] Hỗ trợ nhập giờ dạng `HH:MM` (ví dụ `08:00`, `09:15`) song song với số phút nguyên để demo trực quan, dễ nhìn.

## 8. Ca kiểm thử

✔ = đã được chạy kiểm thử tự động trong `tests/test_main.cpp` và đạt 100%.

| Mã | Tình huống | Kết quả cần đạt | Trạng thái |
|---|---|---|---|
| T01 | Tạo `Car`, `Motorbike` | Đúng loại xe qua `Vehicle`, phương thức ảo `GetTenLoai()` | ✔ |
| T02 | Xe vào khi còn chỗ | Đúng loại ô, gần cổng nhất | ✔ |
| T03 | Hai ô cùng khoảng cách | Ưu tiên mã ô nhỏ hơn | ✔ |
| T04 | Biển số đang gửi | Từ chối, không tạo vé | ✔ |
| T05 | Hết ô xe máy, còn ô ô tô | Không lấy ô ô tô | ✔ |
| T06 | Gửi 75 phút (theo giờ) | Tính 2 giờ = 6.000 đ | ✔ |
| T07 | Phút ra nhỏ hơn phút vào | Báo lỗi, ô vẫn có xe | ✔ |
| T08 | Mã vé không tồn tại | Báo lỗi, không đổi dữ liệu | ✔ |
| T09 | Trả lại vé đã đóng | Từ chối, doanh thu không tăng | ✔ |
| T10 | Đổi chính sách | Dùng công thức mới (25.000 đ theo lượt cho ô tô) | ✔ |
| T11 | Tỷ lệ sử dụng từ 80% | Hiện cảnh báo | ✔ |
| T12 | Tạo nhiều vé | Mã vé khác nhau, tăng dần | ✔ |
| T13 | Nhập chữ thay số | Chuẩn hóa biển số, từ chối ký tự rác | ✔ |
| T14 | Trả hết xe | Tỷ lệ về 0%, doanh thu giữ nguyên | ✔ |
| T15 | Biển số rỗng, số phút âm | Từ chối | ✔ |
| T16 | Xuất rồi nhập | Giữ mã vé, ô có xe, lịch sử, doanh thu, chính sách | ✔ |
| T17 | Đóng rồi mở lại | Khôi phục dữ liệu; mã vé tiếp tục tăng | ✔ |
| T18 | Nhập file lỗi (thiếu `END`, trùng, sai loại/thời gian) | Từ chối an toàn, không đổi dữ liệu và bộ đếm | ✔ |
| T19 | Ghi file thất bại | Giữ bản cũ, ném ngoại lệ báo chưa lưu | ✔ |
| T20 | CSV có dấu phẩy/nháy kép, BOM, CRLF | Đọc/ghi đúng toàn vẹn | ✔ |
| T21 | Nhập bản sao cũ | Dữ liệu thay thế, bộ đếm không giảm | ✔ |

**Nguyên tắc:** thao tác thất bại phải để nguyên trạng thái hệ thống: không mất ô, không có vé ảo, không đổi doanh thu.

## 9. Kịch bản demo 3–5 phút

1. Mở với file mới: `.\ParkingOOP.exe demo_moi.csv`. Chọn `1`: 10 ô trống, hai ô xe máy `102`, `104` cùng cách cổng 5 m.
2. Chọn `2`: xe máy `29A-12345`, phút vào `480` (hoặc `08:00`) → vé `1`, ô `102`.
3. Chọn `4`: tra theo mã vé `1`, rồi theo biển số `29a-12345` (chứng minh chuẩn hóa).
4. Nhận lại cùng biển số: báo trùng.
5. Chọn `3`: vé `1`, phút ra `479` (hoặc `07:59`) → báo lỗi thời gian; chọn `5` xác nhận xe vẫn đang gửi.
6. Chọn `3`: vé `1`, phút ra `555` (hoặc `09:15`) → 75 phút, **6.000 VND**. Chọn `6` và `8` xem thống kê, lịch sử.
7. Trả lại vé `1`: bị từ chối, doanh thu không tăng.
8. Nhận một ô tô, chọn `7` → `2` (theo lượt), trả xe → **25.000 VND**.
9. Chọn `9` xuất `sao_luu.csv`; thoát, mở lại cùng file để thấy dữ liệu còn nguyên; chọn `10` nạp lại bản sao.

Demo cảnh báo: nhận đủ 6 xe máy và 2 ô tô (toàn bãi 80%); xe máy thứ 7 bị từ chối dù còn 2 ô ô tô.

## 10. Câu hỏi có thể gặp khi bảo vệ

1. **Vì sao `Vehicle` là lớp trừu tượng?** Hệ thống làm việc với xe máy hoặc ô tô cụ thể, nhưng cần một giao diện chung để vé giữ phương tiện qua con trỏ lớp cơ sở.
2. **`virtual`, `override` và destructor ảo để làm gì?** Gọi đúng phương thức lớp con qua kiểu lớp cha; hủy đúng đối tượng con qua `unique_ptr<Vehicle>`.
3. **Vì sao bộ đếm vé là `static` còn mã vé thì không?** Bộ đếm dùng chung cả lớp; mã vé là dữ liệu riêng từng vé. Đánh đổi: bộ đếm là trạng thái toàn cục nên khó reset khi test và việc nạp file phải chủ động giữ nó không giảm.
4. **Đa hình thể hiện ở đâu?** `ParkingManager::TraXe` gọi `ChinhSachPhi->TinhPhi(...)`; đổi đối tượng chính sách là đổi công thức mà không sửa quy trình trả xe. Phương thức thuần ảo `GetMa()` và hàm khởi tạo tĩnh `FeePolicy::TaoChinhSach` tập trung logic tạo đối tượng mà không cần `typeid` hay các khối `if/else` phân tán.
5. **`operator<` của `ParkingSlot` có thật sự được dùng không?** Có, `ChonO` so sánh các ô trống bằng nó (khoảng cách, hòa thì mã ô).
6. **Vì sao dùng `unique_ptr`?** Quyền sở hữu rõ ràng, tự giải phóng (RAII), không có `delete` thủ công.
7. **Vì sao `ParkingFileStorage` là `friend`?** Để khôi phục vé với mã cũ và hoán đổi trạng thái đã kiểm tra mà không phải mở setter công khai làm vỡ đóng gói. Đánh đổi: lớp lưu trữ biết cấu trúc nội bộ của hai lớp.
8. **Làm sao bảo đảm không mất dữ liệu khi ghi file lỗi hoặc nạp file hỏng?** Ghi vào file tạm rồi thay file đích; nạp vào bản tạm, kiểm tra hết rồi mới `swap` vào dữ liệu thật.
9. **Vì sao `main.cpp` không tự chọn ô hay tính tiền?** Để tách giao diện khỏi nghiệp vụ, dễ bảo trì và kiểm thử.
10. **“Thông minh” ở đâu?** Ở phân ô tự động theo quy tắc và cảnh báo đầy bãi; không phải AI.

## 11. Tự đánh giá trước khi nộp

- [x] Chỉ cần các file `.h/.cpp` và một lệnh `g++` để build; không cảnh báo với `-Wall -Wextra -Wpedantic`
- [x] Có kế thừa thật (`Vehicle`) và đa hình chạy thật (`FeePolicy`)
- [x] Có `static` và nạp chồng toán tử đúng ngữ nghĩa
- [x] Không trùng biển số đang gửi; không hai xe một ô; không tính tiền hai lần
- [x] Đóng/mở lại không mất dữ liệu; file lỗi bị từ chối an toàn
- [x] Demo được toàn bộ chức năng cốt lõi trong 3–5 phút
- [x] Repo sạch: không còn `parking_data.csv` chạy thử (Giai đoạn 6A)
- [x] Có test tự động trong repo và README khớp với test đó (Giai đoạn 6B)
- [x] Việc tạo `FeePolicy` không còn `typeid`/`if/else` rải rác (Giai đoạn 6C)
- [x] Mỗi thành viên (nếu làm nhóm) giải thích được phần code của mình
