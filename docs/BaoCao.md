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
| Vận đơn | `Shipment` | shipmentID, warehouse, receiverName, trackingCode, weight | getters/setters, toString, screenString (+ hàm tự do `compareShipment` để sắp xếp) |
| Danh mục kho | `WarehouseList` | vector\<Warehouse\> | loadFromFile, saveToFile, searchID, addWarehouse, updateWarehouse, listWarehouses, getUserChoice |
| Danh sách vận đơn | `ShipmentList` | vector\<Shipment\>, tham chiếu WarehouseList | loadFromFile, saveToFile, searchID, addShipment, removeShipment, updateShipment, listShipments, printBasedWarehouseName |
| Menu | `Menu` | — | getChoice(vector\<string\>), getChoice(vector\<Warehouse\>), getChoiceRef |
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
Số được parse bằng `stoi`/`stod` kèm tham số `pos` và kiểm tra **toàn bộ chuỗi** là số
(không chấp nhận "12abc", "12,5" hay "12.5" cho int) nhờ `pos == s.size()`; ngoại lệ
được bắt bằng `try/catch`.

### 3.2. Tìm kiếm (searchID)
Duyệt vector, so sánh `getWarehouseID() == id` (operator== của std::string);
trả về **vị trí** tìm thấy hoặc **−1**. Tìm theo một phần tên kho (menu 7): chuẩn hóa
cả chuỗi tìm và warehouseName về chữ thường (`toLower`) rồi dùng
`string::find` — khớp mọi vị trí, không phân biệt hoa/thường.

### 3.3. Sắp xếp (listShipments + compareShipment)
Copy vector ra bản sao rồi `std::sort` (giữ thứ tự gốc trong danh sách).
Hàm tự do `compareShipment(a, b)` so sánh:
1. warehouseName (đã chuẩn hóa chữ thường) tăng dần;
2. nếu trùng tên kho → shipmentID tăng dần (tie-break).

### 3.4. Đồng bộ Warehouse sau khi sửa (syncWarehouses)
Theo UML đề, Shipment giữ một đối tượng Warehouse (by value). Khi Warehouse bị sửa
(menu 4), các bản sao trong Shipment sẽ cũ → `ShipmentList::syncWarehouses` duyệt
mọi vận đơn, tra lại kho theo ID trong WarehouseList và cập nhật bản sao.

### 3.5. Nhập liệu an toàn (inputLine / inputNonEmpty / inputInt / inputDouble / inputChoice)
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
- **Hàm tự do** (tiện ích, compareShipment) đặt camelCase ở đầu file, trước các class.
- **Thụt lề bằng TAB**, mỗi method một khối, ngoặc nhọn mở cùng dòng.
- **Comment tiếng Việt phủ toàn bộ code:** mỗi class (vai trò), mỗi method (chức
  năng), từng khối xử lý quan trọng (validate, parse, sort, sync).
- **Toàn bộ giao diện console dùng tiếng Việt** (menu, bảng, thông báo). Thông báo
  viết không dấu để tránh lỗi font/codepage trên máy chiếu/máy cũ; tên class,
  attribute, method giữ tiếng Anh đúng yêu cầu đề.

## 5. Phương pháp code cho cả chương trình (quy trình thực hiện)

Toàn bộ chương trình viết trong **một file `ShipmentPrj.cpp`**, theo trình tự
"từ dưới lên" — lớp nền trước, lớp phụ thuộc sau, để luôn biên dịch được từng bước:

1. **Khung hàm tiện ích**: trim, toLower, splitTab, các hàm nhập an toàn
   (inputLine, inputNonEmpty, inputInt, inputDouble, inputChoice, checkInt,
   checkDouble) — mọi lớp bên trên đều dùng lại, viết và test riêng trước.
2. **Lớp trừu tượng `Entity`** + hàm `printEntity` (khung đa hình).
3. **Hai lớp dữ liệu `Warehouse`, `Shipment`**: attribute private, getter/setter
   validate, toString/screenString; hàm tự do `compareShipment` làm tiêu chí sort.
4. **`Menu`**: các hàm nạp chồng getChoice (danh sách chuỗi / danh sách kho) và
   getChoiceRef trả tham chiếu đối tượng được chọn.
5. **`WarehouseList`**: vector + load/save + searchID + add/update/list +
   getUserChoice (phụ thuộc Menu).
6. **`ShipmentList`**: giữ tham chiếu WarehouseList; load/save (kiểm tra tham
   chiếu), add/remove/update, sort, partial search, sync, mở rộng.
7. **`ShipmentManager` + `main()`**: nạp file đúng thứ tự, vòng lặp menu–switch.
8. **Kiểm thử theo 12 kịch bản bắt buộc của đề + 8 kịch bản bổ sung** bằng input
   chuyển hướng (thư mục `tests/`), mỗi kịch bản chạy trong sandbox riêng để không
   phá dữ liệu mẫu; sửa lỗi nếu có.

Nguyên tắc xuyên suốt: *mỗi ràng buộc của đề được chặn ở đúng một nơi* (setter hoặc
hàm nhập), các chức năng gọi lại thay vì lặp code kiểm tra.

## 6. Một số function tiêu biểu

| Function | Lớp | Vai trò |
|---|---|---|
| `loadFromFile(filename)` | WarehouseList / ShipmentList | Đọc file tab-separated, validate từng dòng, báo lỗi số dòng, bỏ qua dòng sai |
| `saveToFile(filename)` | WarehouseList / ShipmentList | Ghi file bằng toString(), RAII tự đóng |
| `searchID(id)` | WarehouseList / ShipmentList | Trả vị trí hoặc −1, so sánh operator== |
| `compareShipment(a, b)` | (tự do) | Tiêu chí std::sort: warehouseName rồi shipmentID |
| `getUserChoice()` | WarehouseList | In menu kho, chọn qua Menu, trả Warehouse |
| `printBasedWarehouseName()` | ShipmentList | Lọc vận đơn theo chuỗi con của tên kho, case-insensitive |
| `syncWarehouses(wl)` | ShipmentList | Đồng bộ bản sao Warehouse trong mọi Shipment sau khi sửa kho |
| `checkCapacityWarnings()` | ShipmentList | Cảnh báo kho có tổng weight vượt sức chứa (sau khi sửa kho) |
| `totalWeightFor(id, exclude)` | ShipmentList | Tổng weight theo kho — phục vụ kiểm tra sức chứa |
| `getChoice(vector<...>)` | Menu | In menu + nhập lựa chọn an toàn, trả chỉ số (nạp chồng) |
| `checkInt / checkDouble` | (tự do) | Parse số nghiêm ngặt bằng stoi/stod + kiểm tra toàn chuỗi |
| `printEntity(const Entity&)` | (tự do) | In đa hình qua tham chiếu lớp cơ sở |
| `run()` | ShipmentManager | Vòng lặp menu chính, điều phối 13 chức năng + Exit |

## 7. Nội dung code mở rộng

1. **Lớp trừu tượng `Entity`** — thể hiện đầy đủ abstraction / inheritance /
   polymorphism (đề chỉ yêu cầu "nếu phù hợp").
2. **Kiểm tra sức chứa kho** (menu 8, 10): từ chối thêm/sửa vận đơn nếu tổng
   weight vượt capacity; thông báo rõ số hiện có + số mới > capacity.
3. **Thống kê theo kho — menu 12 "Thong ke theo tung kho"**: số vận đơn, tổng
   weight, capacity, phần trăm đầy của từng kho.
4. **Tìm vận đơn theo trackingCode — menu 13**: so sánh chính xác bằng operator==.
5. **Cảnh báo vượt sức chứa sau khi sửa kho** (`checkCapacityWarnings`): nếu hạ
   capacity của kho thấp hơn tổng weight hiện có, chương trình cảnh báo ngay.
6. Tiện ích khác: Enter-giữ-giá-trị-cũ khi cập nhật; đồng bộ tên kho sang vận đơn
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

## 9. Kiểm thử — 12 kịch bản bắt buộc (đề mục 7) + 8 kịch bản bổ sung

Chạy tự động bằng `tests/run_tests.sh` (Git Bash): mỗi kịch bản có input
`tests/tXX.in`, log kết quả `tests/tXX.log`, chạy trong `tests/sandbox` với bản
copy dữ liệu gốc. **Kết quả: 20/20 PASS** (biên dịch không warning với -Wall -Wextra).

### 9.1. Hai mươi kịch bản bắt buộc của đề

| # | Kịch bản | Kết quả thực tế (trích log) | Đánh giá |
|---|---|---|---|
| 01 | Nạp + hiển thị 3 Warehouse | `Da doc 3 Warehouse (bo qua 0 dong loi).`, `Da doc 3 Shipment...`; menu 1 in đủ W01–W03, tiêu đề cột "Ten kho / Dia chi / Suc chua" | PASS |
| 02 | Thêm Warehouse: trùng ID, tên rỗng, số sai | `[Loi] ID da ton tai, nhap ID khac!` → nhập lại; `[Loi] Khong duoc de trong`; `abc`, `-5` → `[Loi] Phai nhap so nguyen >= 1!`; nhận `800` → thêm W04 thành công | PASS |
| 03 | Tìm ID có / không | In đúng dòng `W01 North Hub Hanoi 1000`; ID `W99` → `Khong tim thay!` | PASS |
| 04 | Sửa Warehouse + xác nhận | W02 → "Central Hub Updated", Quang Binh, 900; menu 1 và menu 6 đều hiện tên mới (đã đồng bộ Shipment) | PASS |
| 05 | Save warehouses.txt + mở lại đối chiếu | `Da luu 3 Warehouse vao file.`; chạy lại chương trình nạp đúng dữ liệu mới | PASS |
| 06 | Sort theo warehouseName rồi ID (trùng tên) | Thêm W04 trùng tên "North Hub"; thứ tự: Central Hub (S02) → North Hub (**S01, S04, S05** đúng tie-break ID) → South Hub (S03) | PASS |
| 07 | Tìm theo một phần tên kho | `hub` → 3 kết quả; `HUB` (hoa) → 3 kết quả; `xyz` → `Khong tim thay ket qua nao.` | PASS |
| 08 | Thêm Shipment: chọn kho từ menu, trùng ID, tham chiếu | `S01` trùng → `[Loi] ID da ton tai!` → nhập S06; weight `-3` → `[Loi] Phai nhap so >= 0!` → 6.5; S07 weight 800 vượt capacity 700 → `[Tu choi] Vuot qua suc chua cua kho (813.7 > 700)!` | PASS |
| 09 | Xóa ID không có / có | `S99` → `[Loi] Khong tim thay ID!`; `S03` → `Da xoa thanh cong!`, danh sách còn S01, S02 | PASS |
| 10 | Cập nhật Shipment hợp lệ / không hợp lệ | `S99` không tồn tại; weight `-1` → `[Loi] Khoi luong sai -> giu gia tri cu.`; ID mới `S01` trùng → `[Loi] Trung ID khac -> giu ID cu.`; `9.9` hợp lệ → cập nhật thành công | PASS |
| 11 | Save shipments.txt + chạy lại | `Da luu 4 Shipment vao file.`; chạy lại thấy S04 (20.5, South Hub); tìm TR10004 ra S04 | PASS |
| 12 | Thiếu file / dòng sai / menu nhập chữ | Thiếu file → `[Canh bao] Khong mo duoc file...`, danh sách rỗng, không crash; dòng thiếu cột, tên rỗng, capacity `abc`, ID trùng, kho `W99` không tồn tại, weight `-5`/`xyz` → `[Loi dong N]` đúng số dòng; nhập `abc` ở menu → `[Loi] Nhap so tu 0 den 13!`, nhập lại | PASS |

### 9.2. Tám kịch bản bổ sung (kiểm thử biên và tình huống đặc biệt)

| # | Kịch bản | Kết quả thực tế (trích log) | Đánh giá |
|---|---|---|---|
| 13 | Giá trị biên: capacity = 1, weight = 0, weight đúng bằng capacity | Thêm kho W05 capacity 1 (nhập `0` bị chặn → nhập `1`); S90 weight `0` chấp nhận; S91 weight `1` (đúng bằng capacity) chấp nhận; S92 weight `0.1` → `[Tu choi] Vuot qua suc chua cua kho (1.1 > 1)!`; thống kê W05 = `100.0%` | PASS |
| 14 | Định dạng số: dấu phẩy thập phân, chữ, số rất nhỏ, ký pháp mũ | `12,5` → bị từ chối; `abc` → bị từ chối; `0.001` chấp nhận (hiển thị 0.00 do làm tròn 2 chữ số); `1e2` chấp nhận = 100.00 | PASS |
| 15 | Khoảng trắng thừa ở đầu/cuối chuỗi nhập | ID `"  W09  "` → lưu thành `W09`; tên `"Kho   Moi"` giữ khoảng trắng giữa, cắt hai đầu; tìm `"  hub  "` → vẫn ra 3 kết quả | PASS |
| 16 | Đổi kho cho vận đơn + kiểm tra sức chứa khi đổi | S01 chuyển từ W01 (North Hub) sang W03 (South Hub), giữ weight 12.5; thử chuyển sang W02 với weight 800 → `[Tu choi] Vuot suc chua kho -> giu nguyen kho va khoi luong cu!`; danh sách vẫn hiện South Hub 12.50 | PASS |
| 17 | Danh sách rỗng: file trống, lưu danh sách rỗng | Nạp 0 bản ghi từ file rỗng; Save ghi file rỗng; chạy lại vẫn 0 bản ghi, không crash | PASS |
| 18 | Dòng trống trong file + Shipment trùng ID khi nạp | warehouses có dòng trống → nạp đủ 2 kho, bỏ qua dòng trống; shipments dòng 2 trùng `S01` → `[Loi dong 2] Trung ID S01`, S02 vẫn được nạp | PASS |
| 19 | Menu: nhập số âm, số quá lớn, chữ | `-5`, `99`, `abc` → cả 3 lần đều `[Loi] Nhap so tu 0 den 13!`; sau đó nhập `1` chạy bình thường, không dừng chương trình | PASS |
| 20 | Sửa capacity kho xuống thấp hơn tổng khối lượng hiện có | W01 capacity 1000 → 5; chương trình vẫn cập nhật nhưng cảnh báo ngay: `[Canh bao] Kho W01 dang vuot suc chua (12.5 > 5)!`; bảng thống kê hiện `250.0%` | PASS |

**Kiểm tra thêm:**
- File sau Save đúng định dạng TAB (kiểm tra bằng `cat -A`: các cột ngăn bởi `^I`).
- Chọn 0 (Exit) sau khi thêm W04 **không** làm thay đổi warehouses.txt (diff xác nhận).
- Giao diện console toàn bộ tiếng Việt; thông báo không dấu hiển thị ổn định mọi máy.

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
tests/                 — 20 kịch bản kiểm thử (12 bắt buộc + 8 bổ sung): input (.in), log (.log), script chạy
```