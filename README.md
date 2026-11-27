# BÁO CÁO BÀI TẬP LỚN — LẬP TRÌNH HƯỚNG ĐỐI TƯỢNG C++

**Topic 1: Warehouse Logistics Management System** (Quản lý vận chuyển kho hàng)
**Project:** ShipmentPrj — toàn bộ mã nguồn trong một file `ShipmentPrj.cpp`
**Công cụ:** Dev-C++ (TDM-GCC-64, g++ 9.2.0), chuẩn C++17, Windows 11

---

## 1. Phân tích yêu cầu

### 1.1. Bài toán
Một đơn vị vận chuyển cần hệ thống console quản lý:
- **Danh mục Warehouse** (kho hàng): mã, tên, địa chỉ, sức chứa.
- **Các Shipment** (vận đơn): mã, kho chứa, người nhận, mã theo dõi, khối lượng.

Quan hệ nghiệp vụ: **mỗi Shipment thuộc đúng một Warehouse; một Warehouse có thể
chứa nhiều Shipment** (quan hệ 1–nhiều). Dữ liệu nạp từ hai file văn bản khi khởi
động và chỉ ghi lại khi người dùng chọn Save.

### 1.2. Phân tích thành class / object / attributes / methods

| Khái niệm nghiệp vụ | Class | Attributes chính | Methods chính |
|---|---|---|---|
| Kho hàng | `Warehouse` | warehouseID, warehouseName, address, capacity | getters/setters, toString, screenString |
| Vận đơn | `Shipment` | shipmentID, warehouse, receiverName, trackingCode, weight | getters/setters, toString, screenString, operator< |
| Danh mục kho | `WarehouseList` | vector\<Warehouse\> | loadFromFile, saveToFile, searchID, addWarehouse, updateWarehouse, listWarehouses, getUserChoice |
| Danh sách vận đơn | `ShipmentList` | vector\<Shipment\>, tham chiếu WarehouseList | loadFromFile, saveToFile, searchID, addShipment, removeShipment, updateShipment, listShipments, printBasedWarehouseName |
| Menu | `Menu` (template) | — | getChoice\<T\>, getChoiceRef\<T\> |
| Điều phối | `ShipmentManager` | warehouseList, shipmentList | printMenu, run (được gọi từ main) |
| Khuôn mẫu bản ghi | `Entity` (trừu tượng) | — | toString, screenString (thuần ảo) |

### 1.3. Ràng buộc dữ liệu (đề mục 4)
- **Warehouse:** ID không trùng/không rỗng; tên, địa chỉ không rỗng; capacity > 0.
- **Shipment:** ID không trùng/không rỗng; warehouse phải tồn tại (chọn qua menu);
  người nhận, trackingCode không rỗng; weight ≥ 0.
- Khi cập nhật: kiểm tra trùng mã với **các bản ghi khác** (không tính chính nó).
- Khi đọc file: phát hiện dòng sai định dạng / tham chiếu không tồn tại → thông báo
  rõ số dòng + nội dung, bỏ qua dòng lỗi và đọc tiếp.
- So sánh chuỗi bằng `operator==` của `std::string` (so nội dung, không so con trỏ).

## 2. Thiết kế hướng đối tượng

Sơ đồ UML đầy đủ: **`docs/UML.drawio`** (mở bằng draw.io) và **`docs/UML.html`**
(mở bằng trình duyệt để xem/chụp ảnh).

### 2.1. Encapsulation (đóng gói)
Mọi attribute của `Warehouse` và `Shipment` đều **private**; truy xuất qua getter,
thay đổi qua setter **có kiểm tra ràng buộc** (setter trả `false` nếu giá trị vi phạm).
Nhờ vậy không code nào bên ngoài sửa trực tiếp dữ liệu làm phá vỡ tính hợp lệ.
`WarehouseList`/`ShipmentList` cũng giấu vector bên trong, chỉ lộ ra các thao tác
nghiệp vụ (thêm/sửa/xóa/tìm/đọc/ghi).

### 2.2. Abstraction (trừu tượng)
Lớp trừu tượng `Entity` định nghĩa "khuôn mẫu" chung: mọi bản ghi phải biết
`toString()` (dòng ghi file) và `screenString()` (dòng hiển thị) — hai hàm **thuần ảo**
(`= 0`). Người dùng lớp chỉ cần biết "mọi Entity in được ra màn hình và ghi được ra
file", không cần biết chi tiết từng loại.

### 2.3. Inheritance (kế thừa)
`Warehouse : public Entity` và `Shipment : public Entity` — tái sử dụng giao diện
chung, mỗi lớp override hai hàm thuần ảo theo cách riêng.

### 2.4. Polymorphism (đa hình)
Hàm tự do `printEntity(const Entity& e)` gọi `e.screenString()`. Tùy đối tượng thực
là Warehouse hay Shipment mà phiên bản override tương ứng được gọi lúc chạy
(dynamic binding qua `virtual`). Các hàm liệt kê dùng chính hàm này.

### 2.5. Collections
`std::vector<Warehouse>` và `std::vector<Shipment>` là hai "collection" trung tâm;
thêm bằng `push_back`, xóa bằng `erase`, duyệt bằng range-for, sắp xếp bằng `std::sort`.

### 2.6. C++ File I/O (fstream) + RAII
- Đọc: `std::ifstream` + `getline` từng dòng, tách cột bằng TAB.
- Ghi: `std::ofstream`, mỗi bản ghi một dòng từ `toString()`.
- **RAII:** đối tượng ifstream/ofstream tự đóng file khi ra khỏi phạm vi hàm —
  không cần gọi `close()` thủ công, không rò rỉ tài nguyên kể cả khi gặp lỗi.
- Thứ tự nạp bắt buộc: **warehouses.txt trước, shipments.txt sau** để kiểm tra
  tham chiếu warehouse của từng vận đơn.

## 3. Mô tả thuật toán chính

### 3.1. Nạp file và kiểm tra dòng (loadFromFile)
```
mở file (ifstream) — nếu không mở được: cảnh báo, danh sách rỗng, return false
với mỗi dòng (đánh số dòng):
    bỏ qua dòng trống
    tách theo TAB, trim từng cột
    nếu thiếu/ thừa cột            → báo lỗi số dòng + nội dung, bỏ qua
    nếu trường bắt buộc rỗng       → báo lỗi, bỏ qua
    nếu số không parse được / sai miền (capacity ≤ 0, weight < 0) → báo lỗi, bỏ qua
    nếu ID trùng bản ghi đã nạp    → báo lỗi, bỏ qua
    (Shipment) nếu warehouseID không có trong WarehouseList → báo lỗi tham chiếu, bỏ qua
    hợp lệ → tạo đối tượng, push_back vào vector
in tổng kết: số bản ghi nạp được + số dòng lỗi
```
Số được parse bằng `istringstream` và kiểm tra **toàn bộ chuỗi** là số (không chấp
nhận "12abc", "12.5" cho int) nhờ `iss >> ws; iss.eof()`.

### 3.2. Tìm kiếm (searchID)
Duyệt vector, so sánh `getWarehouseID() == id` (operator== của std::string);
trả về **vị trí** tìm thấy hoặc **−1**. Tìm theo một phần tên kho (menu 7): chuẩn hóa
cả chuỗi tìm và warehouseName về chữ thường (`Utils::toLower`) rồi dùng
`string::find` — khớp mọi vị trí, không phân biệt hoa/thường.

### 3.3. Sắp xếp (listShipments + operator<)
Copy vector ra bản sao rồi `std::sort` (giữ thứ tự gốc trong danh sách).
`Shipment::operator<` so sánh:
1. warehouseName (đã chuẩn hóa chữ thường) tăng dần;
2. nếu trùng tên kho → shipmentID tăng dần (tie-break).

### 3.4. Đồng bộ Warehouse sau khi sửa (syncWarehouses)
Theo UML đề, Shipment giữ một đối tượng Warehouse (by value). Khi Warehouse bị sửa
(menu 4), các bản sao trong Shipment sẽ cũ → `ShipmentList::syncWarehouses` duyệt
mọi vận đơn, tra lại kho theo ID trong WarehouseList và cập nhật bản sao.

### 3.5. Nhập liệu an toàn (Utils)
Mọi ô nhập đều đọc bằng `getline` rồi kiểm tra; sai → thông báo và **nhập lại**,
không dùng `cin >>` trực tiếp nên không bao giờ kẹt trạng thái fail. Menu nhập chữ
hoặc số ngoài khoảng → báo lỗi, lặp lại (không dừng chương trình). Cập nhật từng
trường: **Enter để giữ giá trị cũ**.

### 3.6. Kiểm tra sức chứa (mở rộng)
`totalWeightFor(warehouseID, excludeID)` tính tổng weight các vận đơn của kho
( loại trừ vận đơn đang sửa). Thêm/sửa vận đơn bị **từ chối** nếu tổng mới vượt
capacity của kho.

## 4. Coding convention và comment

- **Tên class:** PascalCase (`WarehouseList`, `ShipmentManager`).
- **Tên method/variable:** camelCase, giữ đúng tên đề bài (`loadFromFile`,
  `searchID`, `getUserChoice`, `printBasedWarehouseName`…).
- **Hằng/ macro:** UPPER_SNAKE_CASE; include theo nhóm (chuẩn → Windows).
- **Thụt lề 4 spaces**, mỗi method một khối, ngoặc nhọn mở cùng dòng.
- **Comment tiếng Việt có dấu phủ toàn bộ code:** đầu file (mục đích, cách biên
  dịch), mỗi class (vai trò, tính chất OOP thể hiện), mỗi method (chức năng, tham
  số, giá trị trả về), từng khối xử lý quan trọng (validate, parse, sort, sync).
- Riêng **thông báo console dùng tiếng Việt không dấu** để tránh lỗi font/codepage
  trên máy chiếu/máy cũ; các mục menu giữ **tiếng Anh** đúng yêu cầu đề.

## 5. Phương pháp code cho cả chương trình (quy trình thực hiện)

Toàn bộ chương trình viết trong **một file `ShipmentPrj.cpp`**, theo trình tự
"từ dưới lên" — lớp nền trước, lớp phụ thuộc sau, để luôn biên dịch được từng bước:

1. **Khung tiện ích (`Utils`)**: trim, toLower, splitTab, các hàm nhập an toàn —
   mọi lớp bên trên đều dùng lại, viết và test riêng trước.
2. **Lớp trừu tượng `Entity`** + hàm `printEntity` (khung đa hình).
3. **Hai lớp dữ liệu `Warehouse`, `Shipment`**: attribute private, getter/setter
   validate, toString/screenString, operator< cho Shipment.
4. **`Menu` template**: getChoice/getChoiceRef dùng `if constexpr` (C++17).
5. **`WarehouseList`**: vector + load/save + searchID + add/update/list +
   getUserChoice (phụ thuộc Menu).
6. **`ShipmentList`**: giữ tham chiếu WarehouseList; load/save (kiểm tra tham
   chiếu), add/remove/update, sort, partial search, sync, mở rộng.
7. **`ShipmentManager` + `main()`**: nạp file đúng thứ tự, vòng lặp menu–switch,
   đặt console UTF-8.
8. **Kiểm thử theo 12 kịch bản của đề** bằng input chuyển hướng (thư mục `tests/`),
   mỗi kịch bản chạy trong sandbox riêng để không phá dữ liệu mẫu; sửa lỗi nếu có.

Nguyên tắc xuyên suốt: *mỗi ràng buộc của đề được chặn ở đúng một nơi* (setter hoặc
hàm nhập), các chức năng gọi lại thay vì lặp code kiểm tra.

## 6. Một số function tiêu biểu

| Function | Lớp | Vai trò |
|---|---|---|
| `loadFromFile(filename)` | WarehouseList / ShipmentList | Đọc file tab-separated, validate từng dòng, báo lỗi số dòng, bỏ qua dòng sai |
| `saveToFile(filename)` | WarehouseList / ShipmentList | Ghi file bằng toString(), RAII tự đóng |
| `searchID(id)` | WarehouseList / ShipmentList | Trả vị trí hoặc −1, so sánh operator== |
| `operator<(const Shipment&)` | Shipment | Tiêu chí std::sort: warehouseName rồi shipmentID |
| `getUserChoice()` | WarehouseList | In menu kho, chọn bằng Menu template, trả Warehouse |
| `printBasedWarehouseName()` | ShipmentList | Lọc vận đơn theo chuỗi con của tên kho, case-insensitive |
| `syncWarehouses(wl)` | ShipmentList | Đồng bộ bản sao Warehouse trong mọi Shipment sau khi sửa kho |
| `totalWeightFor(id, exclude)` | ShipmentList | Tổng weight theo kho — phục vụ kiểm tra sức chứa |
| `getChoice<T>(options)` | Menu | Template in menu + nhập lựa chọn an toàn, trả chỉ số |
| `parseInt / parseDouble` | Utils | Parse số nghiêm ngặt (toàn chuỗi phải là số) |
| `printEntity(const Entity&)` | (tự do) | In đa hình qua tham chiếu lớp cơ sở |
| `run()` | ShipmentManager | Vòng lặp menu chính, điều phối 13 chức năng + Exit |

## 7. Nội dung code mở rộng

1. **Lớp trừu tượng `Entity`** — thể hiện đầy đủ abstraction / inheritance /
   polymorphism (đề chỉ yêu cầu "nếu phù hợp").
2. **Kiểm tra sức chứa kho** (menu 8, 10): từ chối thêm/sửa vận đơn nếu tổng
   weight vượt capacity; thông báo rõ số hiện có + số mới > capacity.
3. **Thống kê theo kho — menu 12 "Warehouse statistics"**: số vận đơn, tổng
   weight, capacity, phần trăm đầy của từng kho.
4. **Tìm vận đơn theo trackingCode — menu 13**: so sánh chính xác bằng operator==.
5. Tiện ích khác: Enter-giữ-giá-trị-cũ khi cập nhật; đồng bộ tên kho sang vận đơn
   sau khi sửa kho; xử lý EOF an toàn khi chạy test tự động.

## 8. Hướng dẫn build và chạy

### Cách 1 — Dev-C++ (khuyến nghị)
1. Mở Dev-C++ → File → Open → chọn `ShipmentPrj.cpp`.
2. Tools → Compiler Options → thêm `-std=c++17` (nếu chưa có).
3. Nhấn **F11** (Compile & Run). Đặt `warehouses.txt`, `shipments.txt` cùng thư
   mục với file exe sinh ra (Dev-C++ chạy exe tại thư mục nguồn).

### Cách 2 — build.bat
Chạy `build.bat` trong thư mục dự án (script gọi đúng g++ của Dev-C++):
```
g++ -std=c++17 -Wall -Wextra ShipmentPrj.cpp -o ShipmentPrj.exe
```
Sau đó chạy `ShipmentPrj.exe` tại thư mục chứa 2 file dữ liệu.

### Cách 3 — dòng lệnh
```
"C:\Program Files (x86)\Embarcadero\Dev-Cpp\TDM-GCC-64\bin\g++.exe" -std=c++17 ShipmentPrj.cpp -o ShipmentPrj.exe
ShipmentPrj.exe
```

**Lưu ý vận hành:** chương trình nạp `warehouses.txt` trước, `shipments.txt` sau;
chọn 5/11 để lưu; chọn 0 thoát **không** tự ghi đè dữ liệu.

## 9. Kiểm thử — 12 kịch bản bắt buộc (đề mục 7)

Chạy tự động bằng `tests/run_tests.sh` (Git Bash): mỗi kịch bản có input
`tests/tXX.in`, log kết quả `tests/tXX.log`, chạy trong `tests/sandbox` với bản
copy dữ liệu gốc. **Kết quả: 12/12 PASS** (biên dịch không warning với -Wall -Wextra).

| # | Kịch bản | Kết quả thực tế (trích log) | Đánh giá |
|---|---|---|---|
| 01 | Nạp + hiển thị 3 Warehouse | `Da nap 3 Warehouse`, `Da nap 3 Shipment`; menu 1 in đủ W01–W03 | PASS |
| 02 | Thêm Warehouse: trùng ID, tên rỗng, số sai | `[Loi] ID 'W01' da ton tai` → nhập lại; tên rỗng bị chặn; `abc`, `-5` bị chặn; nhận `800` → thêm W04 thành công | PASS |
| 03 | Tìm ID có / không | `Tim thay: W01 North Hub...`; `Khong tim thay Warehouse co ID 'W99'` | PASS |
| 04 | Sửa Warehouse + xác nhận | W02 → "Central Hub Updated", Quang Binh, 900; menu 1 và menu 6 đều hiện tên mới (đã đồng bộ Shipment) | PASS |
| 05 | Save warehouses.txt + mở lại đối chiếu | `Da luu 3 Warehouse`; chạy lại chương trình nạp đúng dữ liệu mới | PASS |
| 06 | Sort theo warehouseName rồi ID (trùng tên) | Thêm W04 trùng tên "North Hub"; thứ tự: Central Hub (S02) → North Hub (**S01, S04, S05** đúng tie-break ID) → South Hub (S03) | PASS |
| 07 | Tìm theo một phần tên kho | `hub` → 3 kết quả; `HUB` (hoa) → 3 kết quả; `xyz` → "Khong tim thay" | PASS |
| 08 | Thêm Shipment: chọn kho từ menu, trùng ID, tham chiếu | `S01` trùng bị chặn → nhập S06; weight `-3` bị chặn → 6.5; S07 weight 800 vượt capacity 700 → `[Tu choi] ... 13.7 + 800 > 700` | PASS |
| 09 | Xóa ID không có / có | `S99` → "Khong tim thay"; `S03` → "Da xoa", danh sách còn S01, S02 | PASS |
| 10 | Cập nhật Shipment hợp lệ / không hợp lệ | `S99` không tồn tại; weight `-1` → giữ giá trị cũ; ID mới `S01` trùng → giữ ID cũ; `9.9` hợp lệ → cập nhật thành công | PASS |
| 11 | Save shipments.txt + chạy lại | `Da luu 4 Shipment`; chạy lại thấy S04 (20.5, South Hub); tìm TR10004 ra S04 | PASS |
| 12 | Thiếu file / dòng sai / menu nhập chữ | Thiếu file → cảnh báo, danh sách rỗng, không crash; dòng thiếu cột, tên rỗng, capacity `abc`, ID trùng, kho `W99` không tồn tại, weight `-5`/`xyz` → báo đúng số dòng; nhập `abc` ở menu → báo lỗi, nhập lại | PASS |

**Kiểm tra thêm:**
- File sau Save đúng định dạng TAB (kiểm tra bằng `cat -A`: các cột ngăn bởi `^I`).
- Chọn 0 (Exit) sau khi thêm W04 **không** làm thay đổi warehouses.txt (diff xác nhận).
- Tiếng Việt: comment có dấu (UTF-8); console không dấu để tương thích mọi máy.

*Ảnh chụp màn hình: mở `tests/tXX.log` hoặc chạy lại từng kịch bản bằng
`ShipmentPrj.exe < tests\tXX.in` trong thư mục sandbox để chụp bổ sung vào báo cáo nộp.*

## 10. Danh mục sản phẩm nộp

```
ShipmentPrj.cpp        — toàn bộ mã nguồn (comment tiếng Việt đầy đủ)
warehouses.txt         — 3 bản ghi mẫu, tab-separated
shipments.txt          — 3 bản ghi mẫu, tab-separated
build.bat              — script biên dịch bằng g++ của Dev-C++
docs/UML.drawio        — UML Class Diagram (mở/chỉnh sửa bằng draw.io)
docs/UML.html          — UML render sẵn (mở trình duyệt, chụp ảnh được)
docs/BaoCao.md         — báo cáo này
tests/                 — 12 kịch bản kiểm thử: input (.in), log (.log), script chạy
```