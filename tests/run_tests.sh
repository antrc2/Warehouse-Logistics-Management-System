#!/bin/bash
# ============================================================================
#  run_tests.sh - Chay 12 kich ban kiem thu (muc 7 de bai) trong sandbox rieng.
#  Moi test chay trong tests/sandbox voi du lieu goc copy vao, tranh lam
#  thay doi 2 file du lieu mau o thu muc goc. Log luu tai tests/tXX.log.
# ============================================================================
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
T="$ROOT/tests"
SB="$T/sandbox"

# Tao sandbox moi voi du lieu goc
reset() {
  rm -rf "$SB"; mkdir -p "$SB"
  cp "$ROOT/ShipmentPrj.exe" "$SB/"
  cp "$ROOT/warehouses.txt" "$ROOT/shipments.txt" "$SB/"
}

# Chay 1 kich ban: input tu tests/<ten>.in, log ra tests/<ten>.log
run() {
  (cd "$SB" && ./ShipmentPrj.exe < "$T/$1.in" > "$T/$1.log" 2>&1)
  echo "ran $1"
}

reset; run t01                      # Test 01,03,06,07 + mo rong 12,13
reset; run t02                      # Test 02: them warehouse, loi trung/rong/so sai
# Kiem tra Exit khong tu dong ghi de file
if diff -q "$SB/warehouses.txt" "$ROOT/warehouses.txt" >/dev/null; then
  echo "t02 PASS: Exit khong ghi de du lieu"
else
  echo "t02 FAIL: file bi thay doi sau Exit!"
fi
reset; run t04; run t05             # Test 04,05: update + save + chay lai doi chieu
reset; run t06                      # Test 06: sort tie-break trung warehouseName
reset; run t08                      # Test 08: them shipment, trung ID, vuot capacity
reset; run t09                      # Test 09: xoa ID khong co / co
reset; run t10                      # Test 10: update shipment hop le / khong hop le
reset; run t11; run t11b            # Test 11: save shipments + chay lai kiem tra
# Test 12a: thieu file du lieu
rm -rf "$SB"; mkdir -p "$SB"; cp "$ROOT/ShipmentPrj.exe" "$SB/"
run t12a
# Test 12b: dong sai dinh dang + menu nhap chu
reset
cp "$T/bad_warehouses.txt" "$SB/warehouses.txt"
cp "$T/bad_shipments.txt"  "$SB/shipments.txt"
run t12b

# ================= KICH BAN BO SUNG (13-20) =================
reset; run t13                      # Test 13: gia tri bien (capacity 1, weight 0, weight = capacity)
reset; run t14                      # Test 14: dinh dang so (dau phay, chu, 0.001, 1e2)
reset; run t15                      # Test 15: khoang trang thua dau/cuoi chuoi
reset; run t16                      # Test 16: doi kho cho van don + tu choi khi vuot suc chua
# Test 17: du lieu rong - luu danh sach rong
rm -rf "$SB"; mkdir -p "$SB"; cp "$ROOT/ShipmentPrj.exe" "$SB/"
: > "$SB/warehouses.txt"; : > "$SB/shipments.txt"
run t17
# Test 18: dong trong trong file + shipment trung ID
reset
cp "$T/blank_warehouses.txt" "$SB/warehouses.txt"
cp "$T/dup_shipments.txt"    "$SB/shipments.txt"
run t18
reset; run t19                      # Test 19: menu nhap so am / so lon / chu
reset; run t20                      # Test 20: sua capacity xuong duoi tong khoi luong
echo "DONE - xem log trong tests/*.log"