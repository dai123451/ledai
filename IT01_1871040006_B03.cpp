// Ho va ten: Le Thanh Dai
// MSSV: 1871040006
// Lop: KHMT 1801
// Bai: IT01 B03 - Tinh tien dien sinh hoat theo bac thang

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>

using namespace std;

const int BAC_1_MAX = 50;
const int BAC_2_MAX = 100;
const int GIA_BAC_1 = 1984;
const int GIA_BAC_2 = 2050;
const int GIA_BAC_3 = 2380;
const double THUE_GTGT = 0.08;

bool docSoNguyen(const string& s, long long& kq) {
    if (s.empty()) {
        return false;
    }
    istringstream iss(s);
    if (!(iss >> kq)) {
        return false;
    }
    char du;
    if (iss >> du) {
        return false;
    }
    return true;
}

void chucNangChinh() {
    string sDau, sCuoi;
    long long chiSoDau = 0;
    long long chiSoCuoi = 0;

    cout << "Chi so dau: ";
    if (!getline(cin, sDau)) {
        return;
    }
    if (!sDau.empty() && sDau.back() == '\r') {
        sDau.pop_back();
    }
    if (!docSoNguyen(sDau, chiSoDau)) {
        cout << "Loi: Chi so dau khong hop le\n";
        return;
    }
    if (chiSoDau < 0) {
        cout << "Loi: Chi so dau khong duoc am\n";
        return;
    }

    cout << "Chi so cuoi: ";
    if (!getline(cin, sCuoi)) {
        return;
    }
    if (!sCuoi.empty() && sCuoi.back() == '\r') {
        sCuoi.pop_back();
    }
    if (!docSoNguyen(sCuoi, chiSoCuoi)) {
        cout << "Loi: Chi so cuoi khong hop le\n";
        return;
    }
    if (chiSoCuoi < 0) {
        cout << "Loi: Chi so cuoi khong duoc am\n";
        return;
    }

    if (chiSoCuoi < chiSoDau) {
        cout << "Loi: Chi so cuoi nho hon chi so dau\n";
        return;
    }

    long long kwh = chiSoCuoi - chiSoDau;
    long long kwhBac1 = 0;
    long long kwhBac2 = 0;
    long long kwhBac3 = 0;

    if (kwh <= BAC_1_MAX) {
        kwhBac1 = kwh;
    } else if (kwh <= BAC_2_MAX) {
        kwhBac1 = BAC_1_MAX;
        kwhBac2 = kwh - BAC_1_MAX;
    } else {
        kwhBac1 = BAC_1_MAX;
        kwhBac2 = BAC_2_MAX - BAC_1_MAX;
        kwhBac3 = kwh - BAC_2_MAX;
    }

    double tienBac1 = static_cast<double>(kwhBac1) * GIA_BAC_1;
    double tienBac2 = static_cast<double>(kwhBac2) * GIA_BAC_2;
    double tienBac3 = static_cast<double>(kwhBac3) * GIA_BAC_3;

    long long tienDienNguyen = static_cast<long long>(tienBac1 + tienBac2 + tienBac3);
    double thue = tienDienNguyen * THUE_GTGT;
    double tongPhaiTra = tienDienNguyen + thue;
    long long tongLamTron = static_cast<long long>(round(tongPhaiTra));

    cout << "So dien tieu thu: " << kwh << " kWh\n";
    cout << "Bac 1: " << kwhBac1 << " kWh x " << GIA_BAC_1 << " = " << static_cast<long long>(tienBac1) << "\n";
    cout << "Bac 2: " << kwhBac2 << " kWh x " << GIA_BAC_2 << " = " << static_cast<long long>(tienBac2) << "\n";
    cout << "Bac 3: " << kwhBac3 << " kWh x " << GIA_BAC_3 << " = " << static_cast<long long>(tienBac3) << "\n";
    cout << "Tien dien:     " << tienDienNguyen << "\n";
    if (fabs(thue - round(thue)) < 1e-9) {
        cout << "Thue GTGT 8%:  " << static_cast<long long>(round(thue)) << "\n";
    } else {
        cout << "Thue GTGT 8%:  " << fixed << setprecision(1) << thue << "\n";
    }
    cout << "Tong phai tra: " << tongLamTron << " dong\n";
}

void hienThiQuyTac() {
    cout << "=== QUY TAC TINH TIEN DIEN SINH HOAT ===\n";
    cout << "Bac 1 (1 - 50 kWh)    : " << GIA_BAC_1 << " dong/kWh\n";
    cout << "Bac 2 (51 - 100 kWh)  : " << GIA_BAC_2 << " dong/kWh\n";
    cout << "Bac 3 (tu 101 kWh)    : " << GIA_BAC_3 << " dong/kWh\n";
    cout << "Thue GTGT             : 8% tren tien dien\n";
    cout << "Quy tac lam tron      : Lam tron den dong o buoc cuoi (tu 0.5 tro len lam tron len)\n";
}

void chucNangMoRong() {
    string sKwh;
    long long kwh = 0;

    cout << "Nhap so kWh: ";
    if (!getline(cin, sKwh)) {
        return;
    }
    if (!sKwh.empty() && sKwh.back() == '\r') {
        sKwh.pop_back();
    }
    if (!docSoNguyen(sKwh, kwh)) {
        cout << "Loi: So kWh khong hop le\n";
        return;
    }
    if (kwh < 0) {
        cout << "Loi: So kWh khong duoc am\n";
        return;
    }

    if (kwh == 0) {
        cout << "Chua tieu thu kWh nao\n";
    } else if (kwh <= BAC_1_MAX) {
        cout << "Bac 1 - Don gia: " << GIA_BAC_1 << " dong/kWh\n";
    } else if (kwh <= BAC_2_MAX) {
        cout << "Bac 2 - Don gia: " << GIA_BAC_2 << " dong/kWh\n";
    } else {
        cout << "Bac 3 - Don gia: " << GIA_BAC_3 << " dong/kWh\n";
    }
}

int main() {
    cout << "=== CHUONG TRINH TINH TIEN DIEN ===\n";
    cout << "1. Tinh tien dien sinh hoat\n";
    cout << "2. Xem quy tac tinh / bang gia\n";
    cout << "3. Tra cuu bac gia theo so kWh\n";
    cout << "0. Thoat\n";
    cout << "Chon chuc nang: ";

    string sChon;
    if (!getline(cin, sChon)) {
        return 0;
    }
    if (!sChon.empty() && sChon.back() == '\r') {
        sChon.pop_back();
    }

    long long tam = -1;
    int luaChon = -1;
    if (docSoNguyen(sChon, tam) && tam >= 0 && tam <= 9) {
        luaChon = static_cast<int>(tam);
    }

    switch (luaChon) {
        case 1:
            chucNangChinh();
            break;
        case 2:
            hienThiQuyTac();
            break;
        case 3:
            chucNangMoRong();
            break;
        case 0:
            cout << "Tam biet\n";
            break;
        default:
            cout << "Lua chon khong hop le\n";
    }

    return 0;
}
