/*
 * ============================================================================
 *  ShipmentPrj.cpp
 *  BÀI TẬP LỚN - LẬP TRÌNH HƯỚNG ĐỐI TƯỢNG C++
 *  Topic 1: Warehouse Logistics Management System (Quản lý vận chuyển kho hàng)
 *
 *  Toàn bộ chương trình nằm trong MỘT file .cpp duy nhất:
 *    - Utils        : các hàm tiện ích (xử lý chuỗi, nhập liệu an toàn)
 *    - Entity       : lớp trừu tượng (abstraction) - cơ sở cho Warehouse/Shipment
 *    - Warehouse    : thông tin một kho hàng
 *    - Shipment     : thông tin một vận đơn, thuộc về một Warehouse
 *    - Menu         : template in menu và nhập lựa chọn an toàn
 *    - WarehouseList: quản lý vector<Warehouse>, đọc/ghi warehouses.txt
 *    - ShipmentList : quản lý vector<Shipment>, đọc/ghi shipments.txt
 *    - ShipmentManager: vòng lặp menu chính (11 chức năng bắt buộc + mở rộng)
 *
 *  Biên dịch (Dev-C++ / TDM-GCC-64):
 *    g++ -std=c++17 ShipmentPrj.cpp -o ShipmentPrj.exe
 *  Dữ liệu: warehouses.txt và shipments.txt (tab-separated) nằm cạnh file exe.
 *
 *  Ghi chú ngôn ngữ: comment viết tiếng Việt có dấu; riêng thông báo console
 *  dùng tiếng Việt KHÔNG dấu để tránh lỗi font/codepage trên một số máy.
 *  Các mục menu giữ tiếng Anh đúng theo yêu cầu đề bài.
 * ============================================================================
 */

#include <iostream>      // cout, cin, getline
#include <fstream>       // ifstream, ofstream - đọc/ghi file (RAII, tự động đóng)
#include <sstream>       // istringstream/ostringstream - tách ghép chuỗi, định dạng số
#include <string>        // std::string (so sánh bằng operator==, không so con trỏ)
#include <vector>        // std::vector - "collection" chứa danh sách đối tượng
#include <algorithm>     // std::sort
#include <iomanip>       // setw, setprecision, fixed, left - căn cột khi in bảng
#include <cctype>        // tolower - chuẩn hóa chữ hoa/thường
#include <type_traits>   // is_same_v - dùng trong template Menu (if constexpr)

#ifdef _WIN32
#include <windows.h>     // SetConsoleCP / SetConsoleOutputCP - hỗ trợ tiếng Việt UTF-8
#endif

using namespace std;     // cho gọn vì toàn bộ chương trình chỉ có 1 file

/* ============================================================================
 *  NHÓM HÀM TIỆN ÍCH (Utils)
 *  Chuẩn hóa chuỗi và nhập liệu an toàn: mọi hàm nhập đều lặp lại đến khi
 *  dữ liệu hợp lệ, không để cin ở trạng thái fail làm treo chương trình.
 * ==========================================================================*/
namespace Utils {

    // Cắt khoảng trắng/tab/xuống dòng ở hai đầu chuỗi.
    string trim(const string& s) {
        size_t first = s.find_first_not_of(" \t\r\n");
        if (first == string::npos) return "";          // chuỗi toàn khoảng trắng
        size_t last = s.find_last_not_of(" \t\r\n");
        return s.substr(first, last - first + 1);
    }

    // Chuyển chuỗi về chữ thường (ASCII) để so sánh/tìm kiếm KHÔNG phân biệt hoa/thường.
    // Ký tự có dấu của tiếng Việt giữ nguyên (chỉ cần so sánh khớp nội dung).
    string toLower(string s) {
        for (char& c : s) c = (char)tolower((unsigned char)c);
        return s;
    }

    // Tách một dòng thành các cột theo ký tự TAB (định dạng file dữ liệu).
    vector<string> splitTab(const string& line) {
        vector<string> fields;
        string field;
        istringstream iss(line);
        while (getline(iss, field, '\t')) fields.push_back(trim(field));
        return fields;
    }

    // Đọc một dòng từ bàn phím (đã trim). Nếu hết dữ liệu nhập (EOF) thì thoát
    // để tránh vòng lặp vô hạn khi chạy test bằng input chuyển hướng.
    string readLine(const string& prompt) {
        cout << prompt;
        string s;
        if (!getline(cin, s)) {
            cout << "\n[Het du lieu nhap - thoat chuong trinh]\n";
            exit(0);
        }
        return trim(s);
    }

    // Đọc một dòng BẮT BUỘC khác rỗng: nhập rỗng thì yêu cầu nhập lại.
    string readNonEmpty(const string& prompt) {
        while (true) {
            string s = readLine(prompt);
            if (!s.empty()) return s;
            cout << "  [Loi] Gia tri khong duoc rong, vui long nhap lai!\n";
        }
    }

    // Phân tích chuỗi thành số nguyên. Trả về false nếu chuỗi không phải số
    // nguyên hợp lệ (vd "abc", "12.5", "10xyz").
    bool parseInt(const string& s, int& out) {
        istringstream iss(s);
        iss >> out;
        if (iss.fail()) return false;                  // không đọc được số
        iss >> ws;                                     // bỏ khoảng trắng còn lại
        return iss.eof();                              // còn ký tự thừa -> sai
    }

    // Phân tích chuỗi thành số thực (double). Trả về false nếu không hợp lệ.
    bool parseDouble(const string& s, double& out) {
        istringstream iss(s);
        iss >> out;
        if (iss.fail()) return false;
        iss >> ws;
        return iss.eof();
    }

    // Nhập số nguyên >= minVal, lặp lại đến khi hợp lệ (nhập chữ -> báo lỗi).
    int readInt(const string& prompt, int minVal) {
        while (true) {
            string s = readLine(prompt);
            int v;
            if (parseInt(s, v) && v >= minVal) return v;
            cout << "  [Loi] Can nhap so nguyen >= " << minVal << ", vui long nhap lai!\n";
        }
    }

    // Nhập số thực >= minVal, lặp lại đến khi hợp lệ.
    double readDouble(const string& prompt, double minVal) {
        while (true) {
            string s = readLine(prompt);
            double v;
            if (parseDouble(s, v) && v >= minVal) return v;
            cout << "  [Loi] Can nhap so >= " << minVal << ", vui long nhap lai!\n";
        }
    }

    // Nhập số nguyên trong đoạn [lo, hi] - dùng cho menu, nhập sai không làm
    // dừng chương trình mà yêu cầu nhập lại.
    int readIntInRange(const string& prompt, int lo, int hi) {
        while (true) {
            string s = readLine(prompt);
            int v;
            if (parseInt(s, v) && v >= lo && v <= hi) return v;
            cout << "  [Loi] Lua chon khong hop le (can nhap so tu "
                 << lo << " den " << hi << "), vui long nhap lai!\n";
        }
    }
}

/* ============================================================================
 *  LỚP TRỪU TƯỢNG Entity (ABSTRACTION)
 *  Định nghĩa "khuôn mẫu" chung cho mọi bản ghi dữ liệu: mỗi Entity đều phải
 *  biết tạo chuỗi ghi file (toString) và chuỗi hiển thị (screenString).
 *  Warehouse và Shipment kế thừa (INHERITANCE) và override (POLYMORPHISM).
 * ==========================================================================*/
class Entity {
public:
    virtual ~Entity() {}                             // destructor ảo - bắt buộc với lớp có hàm ảo
    virtual string toString() const = 0;             // thuần ảo: dòng dữ liệu ghi file (tab-separated)
    virtual string screenString() const = 0;         // thuần ảo: dòng hiển thị trên màn hình
};

// Hàm in một bản ghi thông qua tham chiếu lớp cơ sở Entity.
// Đây là POLYMORPHISM: tùy đối tượng thực là Warehouse hay Shipment mà
// screenString() tương ứng được gọi (dynamic binding qua virtual).
void printEntity(const Entity& e) {
    cout << e.screenString() << "\n";
}

/* ============================================================================
 *  LỚP Warehouse - một kho hàng trong danh mục
 *  ENCAPSULATION: mọi attribute để private, truy xuất qua getter/setter,
 *  setter kiểm tra ràng buộc dữ liệu (đề mục 4.1 của đề bài).
 * ==========================================================================*/
class Warehouse : public Entity {
private:
    string warehouseID;      // mã định danh - không rỗng, không trùng
    string warehouseName;    // tên kho - không rỗng
    string address;          // địa chỉ - không rỗng
    int    capacity;         // sức chứa (> 0) - mở rộng: giới hạn tổng weight

public:
    // Constructor mặc định.
    Warehouse() : capacity(0) {}

    // Constructor đầy đủ tham số (dùng khi đọc file / thêm mới).
    Warehouse(string id, string name, string addr, int cap)
        : warehouseID(id), warehouseName(name), address(addr), capacity(cap) {}

    // ---- Getters (trả về giá trị, không cho sửa trực tiếp - encapsulation) ----
    string getWarehouseID()   const { return warehouseID; }
    string getWarehouseName() const { return warehouseName; }
    string getAddress()       const { return address; }
    int    getCapacity()      const { return capacity; }

    // ---- Setters: trả về true nếu giá trị hợp lệ, false nếu vi phạm ràng buộc ----
    bool setWarehouseID(const string& v) {
        if (v.empty()) return false;                 // ID không được rỗng
        warehouseID = v; return true;
    }
    bool setWarehouseName(const string& v) {
        if (v.empty()) return false;                 // tên không được rỗng
        warehouseName = v; return true;
    }
    bool setAddress(const string& v) {
        if (v.empty()) return false;                 // địa chỉ không được rỗng
        address = v; return true;
    }
    bool setCapacity(int v) {
        if (v <= 0) return false;                    // capacity phải > 0
        capacity = v; return true;
    }

    // Override từ Entity: tạo dòng ghi file, các cột cách nhau bằng TAB.
    string toString() const override {
        return warehouseID + "\t" + warehouseName + "\t" + address + "\t"
             + to_string(capacity);
    }

    // Override từ Entity: tạo dòng hiển thị dạng bảng (căn cột bằng setw).
    string screenString() const override {
        ostringstream oss;
        oss << left << setw(8)  << warehouseID
                    << setw(20) << warehouseName
                    << setw(16) << address
                    << setw(10) << capacity;
        return oss.str();
    }
};

/* ============================================================================
 *  LỚP Shipment - một vận đơn vận chuyển, thuộc về ĐÚNG MỘT Warehouse.
 *  Quan hệ ASSOCIATION: Shipment -> Warehouse (giữ bản sao Warehouse theo
 *  đúng UML đề bài; ShipmentList sẽ đồng bộ lại khi Warehouse bị sửa).
 * ==========================================================================*/
class Shipment : public Entity {
private:
    string    shipmentID;      // mã vận đơn - không rỗng, không trùng
    Warehouse warehouse;       // kho chứa vận đơn (phải tồn tại trong WarehouseList)
    string    receiverName;    // tên người nhận - không rỗng
    string    trackingCode;    // mã vận đơn theo dõi - không rỗng
    double    weight;          // khối lượng >= 0

public:
    // Constructor mặc định.
    Shipment() : weight(0.0) {}

    // Constructor đầy đủ tham số.
    Shipment(string id, Warehouse wh, string receiver, string tracking, double w)
        : shipmentID(id), warehouse(wh), receiverName(receiver),
          trackingCode(tracking), weight(w) {}

    // ---- Getters ----
    string    getShipmentID()   const { return shipmentID; }
    Warehouse getWarehouse()    const { return warehouse; }
    string    getReceiverName() const { return receiverName; }
    string    getTrackingCode() const { return trackingCode; }
    double    getWeight()       const { return weight; }

    // ---- Setters có kiểm tra ràng buộc (đề mục 4.2) ----
    bool setShipmentID(const string& v) {
        if (v.empty()) return false;
        shipmentID = v; return true;
    }
    void setWarehouse(const Warehouse& v) { warehouse = v; }   // đã chọn từ menu hợp lệ
    bool setReceiverName(const string& v) {
        if (v.empty()) return false;
        receiverName = v; return true;
    }
    bool setTrackingCode(const string& v) {
        if (v.empty()) return false;
        trackingCode = v; return true;
    }
    bool setWeight(double v) {
        if (v < 0) return false;                     // weight phải không âm
        weight = v; return true;
    }

    // operator< : tiêu chí sắp xếp cho std::sort (đề mục 6).
    // Tăng dần theo warehouseName (không phân biệt hoa/thường);
    // nếu trùng tên kho thì tăng dần theo shipmentID.
    bool operator<(const Shipment& other) const {
        string a = Utils::toLower(warehouse.getWarehouseName());
        string b = Utils::toLower(other.warehouse.getWarehouseName());
        if (a != b) return a < b;                    // so sánh nội dung chuỗi
        return shipmentID < other.shipmentID;        // tie-break theo ID
    }

    // Override: dòng ghi file tab-separated (chỉ ghi warehouseID để tham chiếu).
    string toString() const override {
        ostringstream oss;
        oss << setprecision(15) << weight;           // giữ nguyên độ chính xác số thực
        return shipmentID + "\t" + warehouse.getWarehouseID() + "\t"
             + receiverName + "\t" + trackingCode + "\t" + oss.str();
    }

    // Override: dòng hiển thị dạng bảng.
    string screenString() const override {
        ostringstream oss;
        oss << left << setw(8)  << shipmentID
                    << setw(20) << warehouse.getWarehouseName()
                    << setw(18) << receiverName
                    << setw(12) << trackingCode
                    << fixed << setprecision(2) << weight;
        return oss.str();
    }
};

/* ============================================================================
 *  LỚP Menu - template (đề mục 5: int_getChoice / ref_getChoice)
 *  getChoice<T>   : in danh sách lựa chọn đánh số, nhập số an toàn, trả về CHỈ SỐ.
 *  getChoiceRef<T>: trả về THAM CHIẾU đến phần tử được chọn.
 *  Dùng if constexpr (C++17): T là string thì in trực tiếp, ngược lại in
 *  bằng screenString() (Warehouse...).
 * ==========================================================================*/
class Menu {
public:
    // In menu đánh số 1..n, nhập lựa chọn hợp lệ, trả về chỉ số 0-based.
    template<typename T>
    static int getChoice(const vector<T>& options) {
        for (size_t i = 0; i < options.size(); ++i) {
            cout << "  " << (i + 1) << ". ";
            if constexpr (is_same_v<T, string>) cout << options[i];
            else                                cout << options[i].screenString();
            cout << "\n";
        }
        // Nhập số trong [1, n]; nhập chữ / ngoài khoảng -> yêu cầu nhập lại.
        return Utils::readIntInRange("  Nhap lua chon: ", 1, (int)options.size()) - 1;
    }

    // Trả về tham chiếu đến phần tử được chọn (ref_getChoice trong UML).
    template<typename T>
    static T& getChoiceRef(vector<T>& options) {
        return options[getChoice(options)];
    }
};

/* ============================================================================
 *  LỚP WarehouseList - quản lý danh mục Warehouse (vector<Warehouse>)
 *  Đọc/ghi file warehouses.txt, tìm kiếm, thêm, sửa, liệt kê.
 * ==========================================================================*/
class WarehouseList {
private:
    vector<Warehouse> warehouses;    // "collection" chứa toàn bộ kho hàng

public:
    WarehouseList() {}

    // Truy xuất danh sách (chỉ đọc) - phục vụ thống kê, đồng bộ Shipment.
    const vector<Warehouse>& getWarehouses() const { return warehouses; }

    // Tìm Warehouse theo ID bằng operator== của std::string.
    // Trả về VỊ TRÍ tìm thấy trong vector, hoặc -1 nếu không có.
    int searchID(const string& id) const {
        for (size_t i = 0; i < warehouses.size(); ++i)
            if (warehouses[i].getWarehouseID() == id) return (int)i;
        return -1;
    }

    // Nạp danh mục từ file (tab-separated). RAII: ifstream tự động đóng file.
    // Dòng sai định dạng / sai giá trị / trùng ID -> báo lỗi rõ (số dòng + nội dung),
    // bỏ qua dòng đó và tiếp tục đọc các dòng còn lại.
    bool loadFromFile(const string& filename) {
        ifstream in(filename);
        if (!in.is_open()) {
            cout << "[Canh bao] Khong tim thay file '" << filename
                 << "'. Danh muc Warehouse bat dau rong.\n";
            return false;
        }
        string line;
        int lineNo = 0, okCount = 0, errCount = 0;
        while (getline(in, line)) {
            ++lineNo;
            if (Utils::trim(line).empty()) continue;         // bỏ qua dòng trống
            vector<string> f = Utils::splitTab(line);
            // Kiểm tra đủ 4 cột: ID, name, address, capacity
            if (f.size() != 4) {
                cout << "[Loi dong " << lineNo << "] Sai dinh dang (can 4 cot TAB): "
                     << line << "\n";
                ++errCount; continue;
            }
            int cap;
            if (f[0].empty() || f[1].empty() || f[2].empty()) {
                cout << "[Loi dong " << lineNo << "] ID/ten/dia chi khong duoc rong: "
                     << line << "\n";
                ++errCount; continue;
            }
            if (!Utils::parseInt(f[3], cap) || cap <= 0) {
                cout << "[Loi dong " << lineNo << "] capacity phai la so nguyen > 0: "
                     << line << "\n";
                ++errCount; continue;
            }
            if (searchID(f[0]) != -1) {
                cout << "[Loi dong " << lineNo << "] Trung warehouseID '" << f[0]
                     << "' - bo qua.\n";
                ++errCount; continue;
            }
            warehouses.push_back(Warehouse(f[0], f[1], f[2], cap));
            ++okCount;
        }
        cout << "Da nap " << okCount << " Warehouse tu '" << filename << "'";
        if (errCount > 0) cout << " (" << errCount << " dong loi bi bo qua)";
        cout << ".\n";
        return true;
    }

    // Ghi danh mục ra file (mỗi dòng = toString()). RAII: ofstream tự động đóng.
    bool saveToFile(const string& filename) {
        ofstream out(filename);
        if (!out.is_open()) {
            cout << "[Loi] Khong mo duoc file '" << filename << "' de ghi!\n";
            return false;
        }
        for (const Warehouse& w : warehouses) out << w.toString() << "\n";
        cout << "Da luu " << warehouses.size() << " Warehouse vao '" << filename << "'.\n";
        return true;
    }

    // Liệt kê toàn bộ Warehouse dạng bảng (menu 1).
    void listWarehouses() const {
        if (warehouses.empty()) { cout << "Danh muc Warehouse dang rong.\n"; return; }
        cout << left << setw(8) << "ID" << setw(20) << "Warehouse Name"
             << setw(16) << "Address" << setw(10) << "Capacity" << "\n";
        cout << string(54, '-') << "\n";
        for (const Warehouse& w : warehouses) printEntity(w);   // polymorphism
    }

    // In menu danh sách kho, cho người dùng chọn, trả về Warehouse được chọn.
    // Dùng khi thêm/sửa Shipment (ràng buộc: warehouse chọn qua menu).
    Warehouse getUserChoice() {
        if (warehouses.empty()) {
            cout << "[Loi] Chua co Warehouse nao. Hay them Warehouse truoc!\n";
            return Warehouse();
        }
        cout << "Chon Warehouse tu danh sach:\n";
        int idx = Menu::getChoice(warehouses);       // template với T = Warehouse
        return warehouses[idx];
    }

    // Thêm Warehouse mới (menu 2): nhập từng trường, kiểm tra ràng buộc,
    // trùng ID thì yêu cầu nhập lại ID khác.
    void addWarehouse() {
        cout << "--- Them Warehouse moi ---\n";
        string id;
        while (true) {
            id = Utils::readNonEmpty("  warehouseID: ");
            if (searchID(id) == -1) break;           // chưa trùng -> chấp nhận
            cout << "  [Loi] ID '" << id << "' da ton tai, vui long nhap ID khac!\n";
        }
        string name = Utils::readNonEmpty("  warehouseName: ");
        string addr = Utils::readNonEmpty("  address: ");
        int cap = Utils::readInt("  capacity (> 0): ", 1);
        warehouses.push_back(Warehouse(id, name, addr, cap));
        cout << "Da them Warehouse '" << id << "' thanh cong.\n";
    }

    // Cập nhật Warehouse theo ID (menu 4). Mỗi trường: Enter để giữ nguyên.
    // Trả về true nếu có sửa (để ShipmentManager đồng bộ sang ShipmentList).
    bool updateWarehouse() {
        cout << "--- Cap nhat Warehouse ---\n";
        string id = Utils::readNonEmpty("  Nhap warehouseID can sua: ");
        int idx = searchID(id);
        if (idx == -1) {
            cout << "[Loi] Khong tim thay Warehouse co ID '" << id << "'.\n";
            return false;
        }
        Warehouse& w = warehouses[idx];
        cout << "Thong tin hien tai: " << w.screenString() << "\n";
        cout << "(Bo trong / Enter de giu nguyen gia tri cu)\n";

        // Sửa ID: phải khác rỗng và không trùng với các bản ghi KHÁC.
        string s = Utils::readLine("  ID moi: ");
        if (!s.empty()) {
            int other = searchID(s);
            if (other != -1 && other != idx)
                cout << "  [Loi] ID '" << s << "' da trung ban ghi khac -> giu ID cu.\n";
            else w.setWarehouseID(s);
        }
        // Sửa tên / địa chỉ: chỉ nhận giá trị khác rỗng.
        s = Utils::readLine("  Ten moi: ");
        if (!s.empty()) w.setWarehouseName(s);
        s = Utils::readLine("  Dia chi moi: ");
        if (!s.empty()) w.setAddress(s);
        // Sửa capacity: phải là số nguyên > 0, sai thì giữ giá trị cũ.
        s = Utils::readLine("  Capacity moi: ");
        if (!s.empty()) {
            int cap;
            if (Utils::parseInt(s, cap) && cap > 0) w.setCapacity(cap);
            else cout << "  [Loi] Capacity khong hop le -> giu gia tri cu.\n";
        }
        cout << "Da cap nhat: " << w.screenString() << "\n";
        return true;
    }
};

/* ============================================================================
 *  LỚP ShipmentList - quản lý các vận đơn Shipment (vector<Shipment>)
 *  Giữ THAM CHIẾU đến WarehouseList để kiểm tra tham chiếu warehouse tồn tại
 *  và cho chọn kho qua menu. Đọc/ghi shipments.txt.
 * ==========================================================================*/
class ShipmentList {
private:
    vector<Shipment> shipments;      // "collection" chứa toàn bộ vận đơn
    WarehouseList& warehouseList;    // tham chiếu danh mục kho (dùng chung, không copy)

public:
    // Constructor nhận WarehouseList (theo UML: ShipmentList(WarehouseList)).
    ShipmentList(WarehouseList& wl) : warehouseList(wl) {}

    // Tìm Shipment theo ID (operator== của std::string), trả về vị trí hoặc -1.
    int searchID(const string& id) const {
        for (size_t i = 0; i < shipments.size(); ++i)
            if (shipments[i].getShipmentID() == id) return (int)i;
        return -1;
    }

    // Tính tổng weight của các Shipment thuộc kho whID.
    // excludeID: bỏ qua vận đơn này (dùng khi update - tránh tính trùng chính nó).
    double totalWeightFor(const string& whID, const string& excludeID = "") const {
        double sum = 0.0;
        for (const Shipment& s : shipments)
            if (s.getWarehouse().getWarehouseID() == whID && s.getShipmentID() != excludeID)
                sum += s.getWeight();
        return sum;
    }

    // Nạp Shipment từ file. PHẢI nạp warehouses.txt trước để kiểm tra tham chiếu.
    // Dòng sai định dạng, weight âm, warehouseID không tồn tại -> báo lỗi rõ, bỏ qua.
    bool loadFromFile(const string& filename) {
        ifstream in(filename);
        if (!in.is_open()) {
            cout << "[Canh bao] Khong tim thay file '" << filename
                 << "'. Danh sach Shipment bat dau rong.\n";
            return false;
        }
        string line;
        int lineNo = 0, okCount = 0, errCount = 0;
        while (getline(in, line)) {
            ++lineNo;
            if (Utils::trim(line).empty()) continue;
            vector<string> f = Utils::splitTab(line);
            // Cần 5 cột: shipmentID, warehouseID, receiverName, trackingCode, weight
            if (f.size() != 5) {
                cout << "[Loi dong " << lineNo << "] Sai dinh dang (can 5 cot TAB): "
                     << line << "\n";
                ++errCount; continue;
            }
            if (f[0].empty() || f[2].empty() || f[3].empty()) {
                cout << "[Loi dong " << lineNo << "] ID/nguoi nhan/tracking khong duoc rong: "
                     << line << "\n";
                ++errCount; continue;
            }
            // Ràng buộc tham chiếu: warehouse phải tồn tại trong WarehouseList.
            int whIdx = warehouseList.searchID(f[1]);
            if (whIdx == -1) {
                cout << "[Loi dong " << lineNo << "] Warehouse '" << f[1]
                     << "' khong ton tai trong danh muc - bo qua.\n";
                ++errCount; continue;
            }
            double w;
            if (!Utils::parseDouble(f[4], w) || w < 0) {
                cout << "[Loi dong " << lineNo << "] weight phai la so >= 0: "
                     << line << "\n";
                ++errCount; continue;
            }
            if (searchID(f[0]) != -1) {
                cout << "[Loi dong " << lineNo << "] Trung shipmentID '" << f[0]
                     << "' - bo qua.\n";
                ++errCount; continue;
            }
            Warehouse wh = warehouseList.getWarehouses()[whIdx];
            shipments.push_back(Shipment(f[0], wh, f[2], f[3], w));
            ++okCount;
        }
        cout << "Da nap " << okCount << " Shipment tu '" << filename << "'";
        if (errCount > 0) cout << " (" << errCount << " dong loi bi bo qua)";
        cout << ".\n";
        return true;
    }

    // Ghi danh sách Shipment ra file tab-separated (RAII).
    bool saveToFile(const string& filename) {
        ofstream out(filename);
        if (!out.is_open()) {
            cout << "[Loi] Khong mo duoc file '" << filename << "' de ghi!\n";
            return false;
        }
        for (const Shipment& s : shipments) out << s.toString() << "\n";
        cout << "Da luu " << shipments.size() << " Shipment vao '" << filename << "'.\n";
        return true;
    }

    // Liệt kê Shipment ĐÃ SẮP XẾP (menu 6): copy vector rồi std::sort với
    // operator< (warehouseName tăng dần, trùng thì theo shipmentID).
    // Không sort trực tiếp trên vector gốc để giữ thứ tự nhập ban đầu.
    void listShipments() const {
        if (shipments.empty()) { cout << "Danh sach Shipment dang rong.\n"; return; }
        vector<Shipment> sorted = shipments;               // bản sao để sắp xếp
        sort(sorted.begin(), sorted.end());                // dùng Shipment::operator<
        cout << left << setw(8) << "ID" << setw(20) << "Warehouse Name"
             << setw(18) << "Receiver" << setw(12) << "Tracking"
             << "Weight" << "\n";
        cout << string(66, '-') << "\n";
        for (const Shipment& s : sorted) printEntity(s);   // polymorphism
    }

    // Tìm Shipment theo MỘT PHẦN warehouseName (menu 7), không phân biệt hoa/thường.
    void printBasedWarehouseName() const {
        string key = Utils::toLower(Utils::readNonEmpty("  Nhap chuoi tim trong warehouseName: "));
        cout << left << setw(8) << "ID" << setw(20) << "Warehouse Name"
             << setw(18) << "Receiver" << setw(12) << "Tracking" << "Weight" << "\n";
        cout << string(66, '-') << "\n";
        int count = 0;
        for (const Shipment& s : shipments) {
            // "chứa chuỗi": dùng string::find trên chuỗi đã chuẩn hóa về chữ thường.
            if (Utils::toLower(s.getWarehouse().getWarehouseName()).find(key) != string::npos) {
                printEntity(s);
                ++count;
            }
        }
        if (count == 0) cout << "Khong tim thay Shipment nao voi warehouseName chua '"
                             << key << "'.\n";
        else cout << "Tim thay " << count << " Shipment.\n";
    }

    // Thêm Shipment mới (menu 8): chọn Warehouse TỪ MENU, kiểm tra trùng ID,
    // receiver/tracking khác rỗng, weight >= 0.
    // Mở rộng: từ chối nếu tổng weight của kho vượt quá capacity.
    void addShipment() {
        cout << "--- Them Shipment moi ---\n";
        string id;
        while (true) {
            id = Utils::readNonEmpty("  shipmentID: ");
            if (searchID(id) == -1) break;
            cout << "  [Loi] ID '" << id << "' da ton tai, vui long nhap ID khac!\n";
        }
        // Chọn kho từ menu (đảm bảo warehouse tồn tại - ràng buộc đề mục 4.2).
        Warehouse wh = warehouseList.getUserChoice();
        if (wh.getWarehouseID().empty()) return;         // danh mục rỗng -> hủy
        string receiver = Utils::readNonEmpty("  receiverName: ");
        string tracking = Utils::readNonEmpty("  trackingCode: ");
        double w = Utils::readDouble("  weight (>= 0): ", 0.0);
        // Mở rộng: kiểm tra sức chứa của kho.
        double current = totalWeightFor(wh.getWarehouseID());
        if (current + w > wh.getCapacity()) {
            cout << "[Tu choi] Kho '" << wh.getWarehouseName() << "' vuot suc chua: "
                 << "hien co " << current << " + " << w << " > capacity "
                 << wh.getCapacity() << ".\n";
            return;
        }
        shipments.push_back(Shipment(id, wh, receiver, tracking, w));
        cout << "Da them Shipment '" << id << "' thanh cong.\n";
    }

    // Xóa Shipment theo ID (menu 9). Trả về true nếu xóa được.
    bool removeShipment() {
        string id = Utils::readNonEmpty("  Nhap shipmentID can xoa: ");
        int idx = searchID(id);
        if (idx == -1) {
            cout << "[Loi] Khong tim thay Shipment co ID '" << id << "'.\n";
            return false;
        }
        shipments.erase(shipments.begin() + idx);
        cout << "Da xoa Shipment '" << id << "'.\n";
        return true;
    }

    // Cập nhật Shipment theo ID (menu 10). Enter để giữ nguyên giá trị cũ.
    // Kiểm tra: trùng ID với bản ghi khác, weight >= 0, kho chọn lại từ menu,
    // và (mở rộng) không vượt sức chứa kho sau khi sửa.
    bool updateShipment() {
        cout << "--- Cap nhat Shipment ---\n";
        string id = Utils::readNonEmpty("  Nhap shipmentID can sua: ");
        int idx = searchID(id);
        if (idx == -1) {
            cout << "[Loi] Khong tim thay Shipment co ID '" << id << "'.\n";
            return false;
        }
        Shipment& s = shipments[idx];
        cout << "Thong tin hien tai: " << s.screenString() << "\n";
        cout << "(Bo trong / Enter de giu nguyen gia tri cu)\n";

        // ID mới: không trùng với bản ghi khác.
        string str = Utils::readLine("  ID moi: ");
        if (!str.empty()) {
            int other = searchID(str);
            if (other != -1 && other != idx)
                cout << "  [Loi] ID '" << str << "' da trung ban ghi khac -> giu ID cu.\n";
            else s.setShipmentID(str);
        }
        // Đổi kho: hỏi y/n, nếu có thì chọn lại từ menu Warehouse.
        Warehouse newWh = s.getWarehouse();
        str = Utils::readLine("  Doi Warehouse? (y/n): ");
        if (Utils::toLower(str) == "y") {
            Warehouse chosen = warehouseList.getUserChoice();
            if (!chosen.getWarehouseID().empty()) newWh = chosen;
        }
        // Người nhận / tracking: giữ nguyên nếu bỏ trống.
        str = Utils::readLine("  receiverName moi: ");
        if (!str.empty()) s.setReceiverName(str);
        str = Utils::readLine("  trackingCode moi: ");
        if (!str.empty()) s.setTrackingCode(str);
        // Weight mới: phải >= 0, sai thì giữ cũ.
        double newWeight = s.getWeight();
        str = Utils::readLine("  weight moi: ");
        if (!str.empty()) {
            double w;
            if (Utils::parseDouble(str, w) && w >= 0) newWeight = w;
            else cout << "  [Loi] weight khong hop le -> giu gia tri cu.\n";
        }
        // Mở rộng: kiểm tra sức chứa với kho mới + weight mới (bỏ qua chính nó).
        double current = totalWeightFor(newWh.getWarehouseID(), s.getShipmentID());
        if (current + newWeight > newWh.getCapacity()) {
            cout << "[Tu choi] Kho '" << newWh.getWarehouseName() << "' vuot suc chua: "
                 << current << " + " << newWeight << " > " << newWh.getCapacity()
                 << ". Giu nguyen kho/weight cu.\n";
            return true;
        }
        s.setWarehouse(newWh);
        s.setWeight(newWeight);
        cout << "Da cap nhat: " << s.screenString() << "\n";
        return true;
    }

    // Đồng bộ bản sao Warehouse trong mọi Shipment sau khi Warehouse được sửa.
    // (Shipment giữ Warehouse by value theo UML -> cần cập nhật lại thông tin.)
    void syncWarehouses(const WarehouseList& wl) {
        for (Shipment& s : shipments) {
            int idx = wl.searchID(s.getWarehouse().getWarehouseID());
            if (idx != -1) s.setWarehouse(wl.getWarehouses()[idx]);
        }
    }

    // MỞ RỘNG 1: tìm Shipment theo trackingCode (so sánh chính xác bằng operator==).
    void searchByTrackingCode() const {
        string code = Utils::readNonEmpty("  Nhap trackingCode can tim: ");
        int count = 0;
        for (const Shipment& s : shipments)
            if (s.getTrackingCode() == code) { printEntity(s); ++count; }
        if (count == 0) cout << "Khong tim thay Shipment voi trackingCode '" << code << "'.\n";
        else cout << "Tim thay " << count << " Shipment.\n";
    }

    // MỞ RỘNG 2: thống kê theo từng kho - số vận đơn, tổng weight, capacity, % đầy.
    void printStats() const {
        const vector<Warehouse>& whs = warehouseList.getWarehouses();
        if (whs.empty()) { cout << "Chua co Warehouse nao de thong ke.\n"; return; }
        cout << left << setw(8) << "ID" << setw(20) << "Warehouse Name"
             << setw(12) << "Shipments" << setw(14) << "Total Weight"
             << setw(12) << "Capacity" << "% Full" << "\n";
        cout << string(72, '-') << "\n";
        for (const Warehouse& w : whs) {
            int count = 0;
            double sum = totalWeightFor(w.getWarehouseID());
            for (const Shipment& s : shipments)
                if (s.getWarehouse().getWarehouseID() == w.getWarehouseID()) ++count;
            ostringstream oss;
            oss << fixed << setprecision(1) << (100.0 * sum / w.getCapacity()) << "%";
            cout << left << setw(8) << w.getWarehouseID()
                 << setw(20) << w.getWarehouseName()
                 << setw(12) << count
                 << setw(14) << fixed << setprecision(2) << sum
                 << setw(12) << w.getCapacity()
                 << oss.str() << "\n";
        }
    }
};

/* ============================================================================
 *  LỚP ShipmentManager - điều phối chương trình (menu chính)
 *  Nạp warehouses.txt TRƯỚC, shipments.txt SAU (giải quyết liên kết warehouse).
 *  11 chức năng bắt buộc (menu tiếng Anh theo đề) + 2 mở rộng + Exit.
 * ==========================================================================*/
class ShipmentManager {
private:
    WarehouseList warehouseList;                 // danh mục kho
    ShipmentList  shipmentList;                  // danh sách vận đơn (dùng chung warehouseList)

public:
    // Khởi tạo: shipmentList nhận tham chiếu warehouseList.
    ShipmentManager() : shipmentList(warehouseList) {}

    // In menu chính (các mục tiếng Anh đúng theo đề bài).
    void printMenu() const {
        cout << "\n========== WAREHOUSE LOGISTICS MANAGEMENT SYSTEM ==========\n";
        cout << "  1.  List all Warehouses\n";
        cout << "  2.  Add a new Warehouse\n";
        cout << "  3.  Search Warehouse by ID\n";
        cout << "  4.  Update Warehouse\n";
        cout << "  5.  Save Warehouses to warehouses.txt\n";
        cout << "  6.  List all Shipments sorted by warehouseName\n";
        cout << "  7.  Search Shipments by partial warehouseName\n";
        cout << "  8.  Add a new Shipment\n";
        cout << "  9.  Remove Shipment by ID\n";
        cout << " 10.  Update Shipment by ID\n";
        cout << " 11.  Save Shipments to shipments.txt\n";
        cout << " 12.  Warehouse statistics                (mo rong)\n";
        cout << " 13.  Search Shipment by trackingCode     (mo rong)\n";
        cout << "  0.  Exit\n";
        cout << "===========================================================\n";
    }

    // Vòng lặp chính: nạp dữ liệu -> hiện menu -> xử lý lựa chọn -> lặp lại.
    // Lựa chọn sai (chữ, số ngoài khoảng) không làm dừng chương trình.
    int run() {
        cout << "Chuong trinh Quan ly Van chuyen Kho hang (ShipmentPrj)\n";
        cout << "-------------------------------------------------------\n";
        // Thứ tự nạp QUAN TRỌNG: warehouse trước để shipment kiểm tra tham chiếu.
        warehouseList.loadFromFile("warehouses.txt");
        shipmentList.loadFromFile("shipments.txt");

        while (true) {
            printMenu();
            int choice = Utils::readIntInRange("Nhap lua chon (0-13): ", 0, 13);
            switch (choice) {
                case 1:  warehouseList.listWarehouses(); break;
                case 2:  warehouseList.addWarehouse(); break;
                case 3: {
                    // Tìm Warehouse theo ID: searchID trả về vị trí hoặc -1.
                    string id = Utils::readNonEmpty("  Nhap warehouseID can tim: ");
                    int idx = warehouseList.searchID(id);
                    if (idx == -1)
                        cout << "Khong tim thay Warehouse co ID '" << id << "'.\n";
                    else {
                        cout << "Tim thay: " ;
                        printEntity(warehouseList.getWarehouses()[idx]);
                    }
                    break;
                }
                case 4:
                    // Sau khi sửa Warehouse, đồng bộ bản sao trong các Shipment.
                    if (warehouseList.updateWarehouse())
                        shipmentList.syncWarehouses(warehouseList);
                    break;
                case 5:  warehouseList.saveToFile("warehouses.txt"); break;
                case 6:  shipmentList.listShipments(); break;
                case 7:  shipmentList.printBasedWarehouseName(); break;
                case 8:  shipmentList.addShipment(); break;
                case 9:  shipmentList.removeShipment(); break;
                case 10: shipmentList.updateShipment(); break;
                case 11: shipmentList.saveToFile("shipments.txt"); break;
                case 12: shipmentList.printStats(); break;
                case 13: shipmentList.searchByTrackingCode(); break;
                case 0:
                    // Exit: KHÔNG tự động ghi đè dữ liệu (đúng yêu cầu đề bài).
                    cout << "Thoat chuong trinh. Du lieu chua Save se khong duoc ghi.\n";
                    return 0;
            }
        }
    }
};

/* ============================================================================
 *  HÀM main - điểm vào chương trình
 * ==========================================================================*/
int main() {
#ifdef _WIN32
    // Đặt console sang UTF-8 để hỗ trợ hiển thị tiếng Việt.
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    ShipmentManager app;       // tạo đối tượng quản lý (khởi tạo 2 danh sách)
    return app.run();          // chạy vòng lặp menu chính
}