#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

//cac ham ho tro xu ly chuoi va nhap lieu co ban

//xóa khoảng trắng thừa ở 2 đầu chuỗi
string trim(string s) {
	while (!s.empty() && (s[0] == ' ' || s[0] == '\t' || s[0] == '\r' || s[0] == '\n')) {
		s.erase(0, 1);
	}
	while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r' || s.back() == '\n')) {
		s.pop_back();
	}
	return s;
}

//chuyển chuỗi về chữ thường để tìm kiếm ko phân biệt hoa thường
string toLower(string s) {
	for (int i = 0; i < (int)s.size(); i++) {
		if (s[i] >= 'A' && s[i] <= 'Z') {
			s[i] = s[i] + 32;
		}
	}
	return s;
}

//tách 1 dòng thành nhiều cột dựa theo dấu tab
vector<string> splitTab(string line) {
	vector<string> res;
	string temp = "";
	for (int i = 0; i < (int)line.size(); i++) {
		if (line[i] == '\t') {
			res.push_back(trim(temp));
			temp = "";
		} else {
			temp += line[i];
		}
	}
	res.push_back(trim(temp));
	return res;
}

//nhập 1 dòng từ bàn phím
string inputLine(string msg) {
	cout << msg;
	string s;
	if (!getline(cin, s)) {
		exit(0);
	}
	return trim(s);
}

//nhập chuỗi bắt buộc ko dc để trống
string inputNonEmpty(string msg) {
	string s;
	while (true) {
		s = inputLine(msg);
		if (!s.empty()) return s;
		cout << "  [Loi] Khong duoc de trong, nhap lai!\n";
	}
}

//ktra chuỗi có phải số nguyên hợp lệ ko
bool checkInt(string s, int& val) {
	if (s.empty()) return false;
	try {
		size_t pos;
		val = stoi(s, &pos);
		return pos == s.size();
	} catch (...) {
		return false;
	}
}

//ktra chuỗi có phải số thực hợp lệ ko
bool checkDouble(string s, double& val) {
	if (s.empty()) return false;
	try {
		size_t pos;
		val = stod(s, &pos);
		return pos == s.size();
	} catch (...) {
		return false;
	}
}

//nhập số nguyên >= minVal
int inputInt(string msg, int minVal) {
	int val;
	while (true) {
		string s = inputLine(msg);
		if (checkInt(s, val) && val >= minVal) return val;
		cout << "  [Loi] Phai nhap so nguyen >= " << minVal << "!\n";
	}
}

//nhập số thực >= minVal
double inputDouble(string msg, double minVal) {
	double val;
	while (true) {
		string s = inputLine(msg);
		if (checkDouble(s, val) && val >= minVal) return val;
		cout << "  [Loi] Phai nhap so >= " << minVal << "!\n";
	}
}

//nhập lựa chọn menu trong khoảng [minVal, maxVal]
int inputChoice(string msg, int minVal, int maxVal) {
	int val;
	while (true) {
		string s = inputLine(msg);
		if (checkInt(s, val) && val >= minVal && val <= maxVal) return val;
		cout << "  [Loi] Nhap so tu " << minVal << " den " << maxVal << "!\n";
	}
}

//lop co so Entity (tinh truu tuong va da hinh)
class Entity {
	public:
		virtual ~Entity() {}
		virtual string toString() const = 0;
		virtual string screenString() const = 0;
};

//in thông tin đối tượng qua lớp cha
void printEntity(const Entity& e) {
	cout << e.screenString() << "\n";
}

//lop Warehouse quan ly thong tin kho hang
class Warehouse : public Entity {
	private:
		string warehouseID;
		string warehouseName;
		string address;
		int capacity;

	public:
		Warehouse() {
			capacity = 0;
		}

		Warehouse(string id, string name, string addr, int cap) {
			warehouseID = id;
			warehouseName = name;
			address = addr;
			capacity = cap;
		}

		//cac ham get
		string getWarehouseID() const {
			return warehouseID;
		}
		string getWarehouseName() const {
			return warehouseName;
		}
		string getAddress() const {
			return address;
		}
		int getCapacity() const {
			return capacity;
		}

		//cac ham set co ktra dieu kien
		bool setWarehouseID(string v) {
			if (v.empty()) return false;
			warehouseID = v;
			return true;
		}
		bool setWarehouseName(string v) {
			if (v.empty()) return false;
			warehouseName = v;
			return true;
		}
		bool setAddress(string v) {
			if (v.empty()) return false;
			address = v;
			return true;
		}
		bool setCapacity(int v) {
			if (v <= 0) return false;
			capacity = v;
			return true;
		}

		//tạo chuỗi lưu file cách nhau bằng tab
		string toString() const override {
			return warehouseID + "\t" + warehouseName + "\t" + address + "\t" + to_string(capacity);
		}

		//tạo chuỗi hiển thị dạng bảng trên màn hình
		string screenString() const override {
			ostringstream oss;
			oss << left << setw(8) << warehouseID
			    << setw(20) << warehouseName
			    << setw(16) << address
			    << setw(10) << capacity;
			return oss.str();
		}
};

//lop Shipment quan ly thong tin van don
class Shipment : public Entity {
	private:
		string shipmentID;
		Warehouse warehouse;
		string receiverName;
		string trackingCode;
		double weight;

	public:
		Shipment() {
			weight = 0;
		}

		Shipment(string id, Warehouse wh, string receiver, string tracking, double w) {
			shipmentID = id;
			warehouse = wh;
			receiverName = receiver;
			trackingCode = tracking;
			weight = w;
		}

		//cac ham get
		string getShipmentID() const {
			return shipmentID;
		}
		Warehouse getWarehouse() const {
			return warehouse;
		}
		string getReceiverName() const {
			return receiverName;
		}
		string getTrackingCode() const {
			return trackingCode;
		}
		double getWeight() const {
			return weight;
		}

		//cac ham set
		bool setShipmentID(string v) {
			if (v.empty()) return false;
			shipmentID = v;
			return true;
		}
		void setWarehouse(Warehouse v) {
			warehouse = v;
		}
		bool setReceiverName(string v) {
			if (v.empty()) return false;
			receiverName = v;
			return true;
		}
		bool setTrackingCode(string v) {
			if (v.empty()) return false;
			trackingCode = v;
			return true;
		}
		bool setWeight(double v) {
			if (v < 0) return false;
			weight = v;
			return true;
		}

		//tạo chuỗi lưu file
		string toString() const override {
			ostringstream oss;
			oss << weight;
			return shipmentID + "\t" + warehouse.getWarehouseID() + "\t"
			       + receiverName + "\t" + trackingCode + "\t" + oss.str();
		}

		//tạo chuỗi in ra màn hình
		string screenString() const override {
			ostringstream oss;
			oss << left << setw(8) << shipmentID
			    << setw(20) << warehouse.getWarehouseName()
			    << setw(18) << receiverName
			    << setw(12) << trackingCode
			    << fixed << setprecision(2) << weight;
			return oss.str();
		}
};

//ham so sanh de sap xep Shipment theo ten kho tang dan
bool compareShipment(Shipment a, Shipment b) {
	string nameA = toLower(a.getWarehouse().getWarehouseName());
	string nameB = toLower(b.getWarehouse().getWarehouseName());
	if (nameA != nameB) return nameA < nameB;
	return a.getShipmentID() < b.getShipmentID();
}

//lop Menu in danh sach chon va tra ve vi tri hoac doi tuong
class Menu {
	public:
		//in menu cho ds chuỗi
		static int getChoice(vector<string> options) {
			for (int i = 0; i < (int)options.size(); i++) {
				cout << "  " << (i + 1) << ". " << options[i] << "\n";
			}
			return inputChoice("  Nhap lua chon: ", 1, (int)options.size()) - 1;
		}

		//in menu cho ds kho hàng
		static int getChoice(vector<Warehouse> options) {
			for (int i = 0; i < (int)options.size(); i++) {
				cout << "  " << (i + 1) << ". " << options[i].screenString() << "\n";
			}
			return inputChoice("  Nhap lua chon: ", 1, (int)options.size()) - 1;
		}

		//trả về tham chiếu đối tượng kho dc chọn
		static Warehouse& getChoiceRef(vector<Warehouse>& options) {
			int idx = getChoice(options);
			return options[idx];
		}
};

//lop quan ly danh sach Warehouse
class WarehouseList {
	private:
		vector<Warehouse> warehouses;

	public:
		vector<Warehouse> getWarehouses() const {
			return warehouses;
		}

		//tìm vị trí kho theo id, ko thấy trả về -1
		int searchID(string id) const {
			for (int i = 0; i < (int)warehouses.size(); i++) {
				if (warehouses[i].getWarehouseID() == id) return i;
			}
			return -1;
		}

		//đọc dl kho từ file
		bool loadFromFile(string filename) {
			ifstream in(filename);
			if (!in.is_open()) {
				cout << "[Canh bao] Khong mo duoc file " << filename << "\n";
				return false;
			}
			string line;
			int lineNo = 0, ok = 0, err = 0;
			while (getline(in, line)) {
				lineNo++;
				if (trim(line).empty()) continue;
				vector<string> f = splitTab(line);
				if (f.size() != 4) {
					cout << "[Loi dong " << lineNo << "] Sai dinh dang cot: " << line << "\n";
					err++;
					continue;
				}
				int cap;
				if (f[0].empty() || f[1].empty() || f[2].empty() || !checkInt(f[3], cap) || cap <= 0) {
					cout << "[Loi dong " << lineNo << "] Du lieu khong hop le: " << line << "\n";
					err++;
					continue;
				}
				if (searchID(f[0]) != -1) {
					cout << "[Loi dong " << lineNo << "] Trung ID " << f[0] << "\n";
					err++;
					continue;
				}
				warehouses.push_back(Warehouse(f[0], f[1], f[2], cap));
				ok++;
			}
			in.close();
			cout << "Da doc " << ok << " Warehouse (bo qua " << err << " dong loi).\n";
			return true;
		}

		//lưu ds kho ra file
		bool saveToFile(string filename) {
			ofstream out(filename);
			if (!out.is_open()) {
				cout << "[Loi] Khong ghi duoc file " << filename << "\n";
				return false;
			}
			for (int i = 0; i < (int)warehouses.size(); i++) {
				out << warehouses[i].toString() << "\n";
			}
			out.close();
			cout << "Da luu " << warehouses.size() << " Warehouse vao file.\n";
			return true;
		}
//in toàn bộ ds kho
		void listWarehouses() const {
			if (warehouses.empty()) {
				cout << "Danh sach Warehouse rong.\n";
				return;
			}
			cout << left << setw(8) << "ID" << setw(20) << "Ten kho"
			     << setw(16) << "Dia chi" << setw(10) << "Suc chua" << "\n";
			cout << "------------------------------------------------------\n";
			for (int i = 0; i < (int)warehouses.size(); i++) {
				printEntity(warehouses[i]);
			}
		}
//cho người dùng chọn 1 kho từ menu
		Warehouse getUserChoice() {
			if (warehouses.empty()) {
				cout << "[Loi] Chua co kho nao, hay them kho truoc!\n";
				return Warehouse();
			}
			cout << "Chon Warehouse:\n";
			return Menu::getChoiceRef(warehouses);
		}
//thêm kho mới
		void addWarehouse() {
			cout << "--- Them Warehouse ---\n";
			string id;
			while (true) {
				id = inputNonEmpty("  Nhap ID: ");
				if (searchID(id) == -1) break;
				cout << "  [Loi] ID da ton tai, nhap ID khac!\n";
			}
			string name = inputNonEmpty("  Nhap ten kho: ");
			string addr = inputNonEmpty("  Nhap dia chi: ");
			int cap = inputInt("  Nhap suc chua (>0): ", 1);
			warehouses.push_back(Warehouse(id, name, addr, cap));
			cout << "Them thanh cong!\n";
		}
//sửa thông tin kho
		bool updateWarehouse() {
			cout << "--- Sua Warehouse ---\n";
			string id = inputNonEmpty("  Nhap ID kho can sua: ");
			int idx = searchID(id);
			if (idx == -1) {
				cout << "[Loi] Khong tim thay ID!\n";
				return false;
			}
			cout << "Hien tai: " << warehouses[idx].screenString() << "\n";
			cout << "(Nhan Enter de bo qua neu khong muon sua)\n";
			string s = inputLine("  ID moi: ");
			if (!s.empty()) {
				int check = searchID(s);
				if (check != -1 && check != idx) cout << "  [Loi] Trung ID khac -> giu ID cu.\n";
				else warehouses[idx].setWarehouseID(s);
			}
			s = inputLine("  Ten moi: ");
			if (!s.empty()) warehouses[idx].setWarehouseName(s);
			s = inputLine("  Dia chi moi: ");
			if (!s.empty()) warehouses[idx].setAddress(s);
			s = inputLine("  Suc chua moi: ");
			if (!s.empty()) {
				int cap;
				if (checkInt(s, cap) && cap > 0) warehouses[idx].setCapacity(cap);
				else cout << "  [Loi] Suc chua sai -> giu gia tri cu.\n";
			}
			cout << "Cap nhat xong!\n";
			return true;
		}
};
//lop quan ly danh sach Shipment
class ShipmentList {
	private:
		vector<Shipment> shipments;
		WarehouseList& warehouseList;
	public:
		ShipmentList(WarehouseList& wl) : warehouseList(wl) {}
//tìm vị trí vận đơn theo id
		int searchID(string id) const {
			for (int i = 0; i < (int)shipments.size(); i++) {
				if (shipments[i].getShipmentID() == id) return i;
			}
			return -1;
		}
//tính tổng khối lượng hàng đang có trong 1 kho (trừ đơn excludeID)
		double totalWeightFor(string whID, string excludeID = "") const {
			double sum = 0;
			for (int i = 0; i < (int)shipments.size(); i++) {
				if (shipments[i].getWarehouse().getWarehouseID() == whID &&
				        shipments[i].getShipmentID() != excludeID) {
					sum += shipments[i].getWeight();
				}
			}
			return sum;
		}
//đọc ds vận đơn từ file
		bool loadFromFile(string filename) {
			ifstream in(filename);
			if (!in.is_open()) {
				cout << "[Canh bao] Khong mo duoc file " << filename << "\n";
				return false;
			}
			string line;
			int lineNo = 0, ok = 0, err = 0;
			while (getline(in, line)) {
				lineNo++;
				if (trim(line).empty()) continue;
				vector f = splitTab(line);
				if (f.size() != 5) {
					cout << "[Loi dong " << lineNo << "] Sai dinh dang cot: " << line << "\n";
					err++;
					continue;
				}
				int whIdx = warehouseList.searchID(f[1]);
				double w;
				if (f[0].empty() || f[2].empty() || f[3].empty() || whIdx == -1 || !checkDouble(f[4], w) || w < 0) {
					cout << "[Loi dong " << lineNo << "] Du lieu loi hoac khong thay kho: " << line << "\n";
					err++;
					continue;
				}
				if (searchID(f[0]) != -1) {
					cout << "[Loi dong " << lineNo << "] Trung ID " << f[0] << "\n";
					err++;
					continue;
				}
				Warehouse wh = warehouseList.getWarehouses()[whIdx];
				shipments.push_back(Shipment(f[0], wh, f[2], f[3], w));
				ok++;
			}
			in.close();
			cout << "Da doc " << ok << " Shipment (bo qua " << err << " dong loi).\n";
			return true;
		}
//lưu ds vận đơn ra file
		bool saveToFile(string filename) {
			ofstream out(filename);
			if (!out.is_open()) {
				cout << "[Loi] Khong ghi duoc file " << filename << "\n";
				return false;
			}
			for (int i = 0; i < (int)shipments.size(); i++) {
				out << shipments[i].toString() << "\n";
			}
			out.close();
			cout << "Da luu " << shipments.size() << " Shipment vao file.\n";
			return true;
		}
//in ds vận đơn đã sắp xếp theo tên kho
		void listShipments() const {
			if (shipments.empty()) {
				cout << "Danh sach Shipment rong.\n";
				return;
			}
			vector temp = shipments;
			sort(temp.begin(), temp.end(), compareShipment);
			cout << left << setw(8) << "ID" << setw(20) << "Ten kho"
			     << setw(18) << "Nguoi nhan" << setw(12) << "Ma theo doi"
			     << "Khoi luong" << "\n";
			cout << "------------------------------------------------------------------\n";
			for (int i = 0; i < (int)temp.size(); i++) {
				printEntity(temp[i]);
			}
		}
//tìm vận đơn theo tên kho (tìm gần đúng)
		void printBasedWarehouseName() const {
			string key = toLower(inputNonEmpty("  Nhap ten kho can tim: "));
			cout << left << setw(8) << "ID" << setw(20) << "Ten kho"
			     << setw(18) << "Nguoi nhan" << setw(12) << "Ma theo doi"
			     << "Khoi luong" << "\n";
			cout << "------------------------------------------------------------------\n";
			int cnt = 0;
			for (int i = 0; i < (int)shipments.size(); i++) {
				string wName = toLower(shipments[i].getWarehouse().getWarehouseName());
				if (wName.find(key) != string::npos) {
					printEntity(shipments[i]);
					cnt++;
				}
			}
			if (cnt == 0) cout << "Khong tim thay ket qua nao.\n";
		}
//thêm vận đơn mới
		void addShipment() {
			cout << "--- Them Shipment ---\n";
			string id;
			while (true) {
				id = inputNonEmpty("  Nhap ID: ");
				if (searchID(id) == -1) break;
				cout << "  [Loi] ID da ton tai!\n";
			}
			Warehouse wh = warehouseList.getUserChoice();
			if (wh.getWarehouseID().empty()) return;
			string receiver = inputNonEmpty("  Nhap nguoi nhan: ");
			string tracking = inputNonEmpty("  Nhap ma tracking: ");
			double w = inputDouble("  Nhap khoi luong (>=0): ", 0);
//ktra xem kho có đủ sức chứa ko
			double curWeight = totalWeightFor(wh.getWarehouseID());
			if (curWeight + w > wh.getCapacity()) {
				cout << "[Tu choi] Vuot qua suc chua cua kho (" << curWeight + w << " > " << wh.getCapacity() << ")!\n";
				return;
			}
			shipments.push_back(Shipment(id, wh, receiver, tracking, w));
			cout << "Them thanh cong!\n";
		}
//xóa vận đơn theo id
		bool removeShipment() {
			string id = inputNonEmpty("  Nhap ID can xoa: ");
			int idx = searchID(id);
			if (idx == -1) {
				cout << "[Loi] Khong tim thay ID!\n";
				return false;
			}
			shipments.erase(shipments.begin() + idx);
			cout << "Da xoa thanh cong!\n";
			return true;
		}
//sửa thông tin vận đơn
		bool updateShipment() {
			cout << "--- Sua Shipment ---\n";
			string id = inputNonEmpty("  Nhap ID can sua: ");
			int idx = searchID(id);
			if (idx == -1) {
				cout << "[Loi] Khong tim thay ID!\n";
				return false;
			}
			cout << "Hien tai: " << shipments[idx].screenString() << "\n";
			cout << "(Nhan Enter de giu gia tri cu)\n";
			string s = inputLine("  ID moi: ");
			if (!s.empty()) {
				int check = searchID(s);
				if (check != -1 && check != idx) cout << "  [Loi] Trung ID khac -> giu ID cu.\n";
				else shipments[idx].setShipmentID(s);
			}
			Warehouse newWh = shipments[idx].getWarehouse();
			s = inputLine("  Doi kho khac? (y/n): ");
			if (toLower(s) == "y") {
				Warehouse chosen = warehouseList.getUserChoice();
				if (!chosen.getWarehouseID().empty()) newWh = chosen;
			}
			s = inputLine("  Nguoi nhan moi: ");
			if (!s.empty()) shipments[idx].setReceiverName(s);
			s = inputLine("  Ma tracking moi: ");
			if (!s.empty()) shipments[idx].setTrackingCode(s);
			double newW = shipments[idx].getWeight();
			s = inputLine("  Khoi luong moi: ");
			if (!s.empty()) {
				double w;
				if (checkDouble(s, w) && w >= 0) newW = w;
				else cout << "  [Loi] Khoi luong sai -> giu gia tri cu.\n";
			}
//ktra sức chứa sau khi sửa
			double curWeight = totalWeightFor(newWh.getWarehouseID(), shipments[idx].getShipmentID());
			if (curWeight + newW > newWh.getCapacity()) {
				cout << "[Tu choi] Vuot suc chua kho -> giu nguyen kho va khoi luong cu!\n";
				return true;
			}
			shipments[idx].setWarehouse(newWh);
			shipments[idx].setWeight(newW);
			cout << "Cap nhat xong!\n";
			return true;
		}
//cảnh báo nếu có kho bị vượt sức chứa (vd sau khi sửa capacity xuống quá thấp)
		void checkCapacityWarnings() const {
			vector whs = warehouseList.getWarehouses();
			for (int i = 0; i < (int)whs.size(); i++) {
				double total = totalWeightFor(whs[i].getWarehouseID());
				if (total > whs[i].getCapacity()) {
					cout << "[Canh bao] Kho " << whs[i].getWarehouseID()
					     << " dang vuot suc chua (" << total << " > "
					     << whs[i].getCapacity() << ")!\n";
				}
			}
		}
//cập nhật lại thông tin kho bên trong vận đơn khi kho bị sửa
		void syncWarehouses(const WarehouseList& wl) {
			vector listWh = wl.getWarehouses();
			for (int i = 0; i < (int)shipments.size(); i++) {
				int idx = wl.searchID(shipments[i].getWarehouse().getWarehouseID());
				if (idx != -1) {
					shipments[i].setWarehouse(listWh[idx]);
				}
			}
		}
//tìm vận đơn theo mã tracking
		void searchByTrackingCode() const {
			string code = inputNonEmpty("  Nhap ma tracking: ");
			int cnt = 0;
			for (int i = 0; i < (int)shipments.size(); i++) {
				if (shipments[i].getTrackingCode() == code) {
					printEntity(shipments[i]);
					cnt++;
				}
			}
			if (cnt == 0) cout << "Khong tim thay!\n";
		}
//thống kê số đơn và tổng khối lượng từng kho
		void printStats() const {
			vector whs = warehouseList.getWarehouses();
			if (whs.empty()) {
				cout << "Chua co kho nao.\n";
				return;
			}
			cout << left << setw(8) << "ID" << setw(20) << "Ten kho"
			     << setw(12) << "So van don" << setw(18) << "Tong khoi luong"
			     << setw(12) << "Suc chua" << "% day" << "\n";
			cout << "------------------------------------------------------------------------\n";
			for (int i = 0; i < (int)whs.size(); i++) {
				int cnt = 0;
				double sum = totalWeightFor(whs[i].getWarehouseID());
				for (int j = 0; j < (int)shipments.size(); j++) {
					if (shipments[j].getWarehouse().getWarehouseID() == whs[i].getWarehouseID()) {
						cnt++;
					}
				}
				double percent = 100.0 * sum / whs[i].getCapacity();
				cout << left << setw(8) << whs[i].getWarehouseID()
				     << setw(20) << whs[i].getWarehouseName()
				     << setw(12) << cnt
				     << setw(18) << fixed << setprecision(2) << sum
				     << setw(12) << whs[i].getCapacity()
				     << fixed << setprecision(1) << percent << "%\n";
			}
		}
};
//lop dieu khien menu chinh
class ShipmentManager {
	private:
		WarehouseList warehouseList;
		ShipmentList shipmentList;
	public:
		ShipmentManager() : shipmentList(warehouseList) {}
		void printMenu() const {
			cout << "\n========== HE THONG QUAN LY VAN CHUYEN KHO HANG ===========\n";
			cout << "  1.  Liet ke danh sach kho hang\n";
			cout << "  2.  Them kho hang moi\n";
			cout << "  3.  Tim kho hang theo ID\n";
			cout << "  4.  Cap nhat kho hang\n";
			cout << "  5.  Luu kho hang vao warehouses.txt\n";
			cout << "  6.  Liet ke van don theo ten kho\n";
			cout << "  7.  Tim van don theo ten kho (gan dung)\n";
			cout << "  8.  Them van don moi\n";
			cout << "  9.  Xoa van don theo ID\n";
			cout << " 10.  Cap nhat van don theo ID\n";
			cout << " 11.  Luu van don vao shipments.txt\n";
			cout << " 12.  Thong ke theo tung kho (mo rong)\n";
			cout << " 13.  Tim van don theo trackingCode (mo rong)\n";
			cout << "  0.  Thoat chuong trinh\n";
			cout << "===========================================================\n";
		}
		void run() {
			warehouseList.loadFromFile("warehouses.txt");
			shipmentList.loadFromFile("shipments.txt");
			while (true) {
				printMenu();
				int choice = inputChoice("Nhap lua chon (0-13): ", 0, 13);
				switch (choice) {
					case 1:
						warehouseList.listWarehouses();
						break;
					case 2:
						warehouseList.addWarehouse();
						break;
					case 3: {
						string id = inputNonEmpty("  Nhap ID kho can tim: ");
						int idx = warehouseList.searchID(id);
						if (idx == -1) cout << "Khong tim thay!\n";
						else printEntity(warehouseList.getWarehouses()[idx]);
						break;
					}
					case 4:
						if (warehouseList.updateWarehouse()) {
							shipmentList.syncWarehouses(warehouseList);
							shipmentList.checkCapacityWarnings();
						}
						break;
					case 5:
						warehouseList.saveToFile("warehouses.txt");
						break;
					case 6:
						shipmentList.listShipments();
						break;
					case 7:
						shipmentList.printBasedWarehouseName();
						break;
					case 8:
						shipmentList.addShipment();
						break;
					case 9:
						shipmentList.removeShipment();
						break;
					case 10:
						shipmentList.updateShipment();
						break;
					case 11:
						shipmentList.saveToFile("shipments.txt");
						break;
					case 12:
						shipmentList.printStats();
						break;
					case 13:
						shipmentList.searchByTrackingCode();
						break;
					case 0:
						cout << "Thoat chuong trinh.\n";
						return;
				}
			}
		}
};
int main() {
	ShipmentManager app;
	app.run();
	return 0;
}
