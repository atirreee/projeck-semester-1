#include <iostream>
#include <vector>
#include <limits>
#include <cstdlib>
using namespace std;

struct Parkir {
    string plat;
    int jamMasuk, menitMasuk;
    int jamKeluar, menitKeluar;
    int totalJam, totalMenit;
    int totalBiaya;
    int jenis; // 1 = motor, 2 = mobil
};

// =====================
// CLEAR SCREEN
// =====================
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// =====================
// FORMAT WAKTU
// =====================
string fmt(int x) {
    return (x < 10 ? "0" : "") + to_string(x);
}

string fmtTime(int h, int m) {
    return fmt(h) + "." + fmt(m);
}

// =====================
// PARSE JAM hh.mm
// =====================
bool parseTime(string t, int &h, int &m) {
    size_t pos = t.find('.');
    if (pos == string::npos) return false;
    try {
        h = stoi(t.substr(0, pos));
        m = stoi(t.substr(pos + 1));
    } catch (...) {
        return false;
    }
    return h >= 0 && h < 24 && m >= 0 && m < 60;
}

// =====================
// HITUNG DURASI & BIAYA
// =====================
void hitungDurasi(Parkir &p) {
    int masuk = p.jamMasuk * 60 + p.menitMasuk;
    int keluar = p.jamKeluar * 60 + p.menitKeluar;

    if (keluar < masuk) keluar += 24 * 60;

    int durasi = keluar - masuk;
    p.totalJam = durasi / 60;
    p.totalMenit = durasi % 60;

    int tarif = (p.jenis == 1 ? 2000 : 3000);
    p.totalBiaya = p.totalJam * tarif + (p.totalMenit > 0 ? tarif : 0);
}

// =====================
vector<Parkir> dataMotor, dataMobil;
// =====================

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// =====================
// KENDARAAN MASUK
// =====================
void kendaraanMasuk() {
    clearScreen();
    string plat, waktu;
    int jenis;

    cout << "=== KENDARAAN MASUK ===\n";
    do {
        cout << "1. Motor\n2. Mobil\nPilih: ";
        if (!(cin >> jenis)) {
            clearInput();
            jenis = 0;
        }
    } while (jenis != 1 && jenis != 2);

    clearInput();
    cout << "Plat Nomor: ";
    getline(cin, plat);

    for (auto &d : dataMotor)
        if (d.plat == plat && d.jamKeluar == -1) {
            cout << "Kendaraan belum keluar!\n";
            cin.get();
            return;
        }

    for (auto &d : dataMobil)
        if (d.plat == plat && d.jamKeluar == -1) {
            cout << "Kendaraan belum keluar!\n";
            cin.get();
            return;
        }

    int h, m;
    while (true) {
        cout << "Jam Masuk (hh.mm): ";
        getline(cin, waktu);
        if (parseTime(waktu, h, m)) break;
        cout << "Format salah!\n";
    }

    Parkir p = {plat, h, m, -1, -1, 0, 0, 0, jenis};
    (jenis == 1 ? dataMotor : dataMobil).push_back(p);

    cout << "Berhasil! Tekan Enter...";
    cin.get();
}

// =====================
// KENDARAAN KELUAR
// =====================
void kendaraanKeluar() {
    clearScreen();
    string plat, waktu;
    cout << "=== KENDARAAN KELUAR ===\n";
    cout << "Plat Nomor: ";
    cin >> plat;

    Parkir *p = nullptr;
    for (auto &d : dataMotor)
        if (d.plat == plat && d.jamKeluar == -1) p = &d;
    for (auto &d : dataMobil)
        if (d.plat == plat && d.jamKeluar == -1) p = &d;

    if (!p) {
        cout << "Data tidak ditemukan!\n";
        clearInput();
        cin.get();
        return;
    }

    clearInput();
    int h, m;
    while (true) {
        cout << "Jam Keluar (hh.mm): ";
        getline(cin, waktu);
        if (parseTime(waktu, h, m)) break;
        cout << "Format salah!\n";
    }

    p->jamKeluar = h;
    p->menitKeluar = m;
    hitungDurasi(*p);

    clearScreen();
    cout << "=== STRUK PARKIR ===\n";
    cout << "Plat   : " << p->plat << endl;
    cout << "Durasi : " << p->totalJam << " jam " << p->totalMenit << " menit\n";
    cout << "Biaya  : Rp " << p->totalBiaya << endl;
    cout << "Tekan Enter...";
    cin.get();
}

// =====================
// MENU 3 (TANPA REFRESH)
// =====================
void daftarParkirAktif() {
    clearScreen();
    cout << "=== DAFTAR KENDARAAN PARKIR ===\n";

    int mtr = 0, mbl = 0;

    cout << "\n-- MOTOR --\n";
    for (auto &d : dataMotor)
        if (d.jamKeluar == -1)
            cout << ++mtr << ". " << d.plat << " (" << fmtTime(d.jamMasuk, d.menitMasuk) << ")\n";
    if (mtr == 0) cout << "(Kosong)\n";

    cout << "\n-- MOBIL --\n";
    for (auto &d : dataMobil)
        if (d.jamKeluar == -1)
            cout << ++mbl << ". " << d.plat << " (" << fmtTime(d.jamMasuk, d.menitMasuk) << ")\n";
    if (mbl == 0) cout << "(Kosong)\n";

    cout << "\nTekan Enter untuk kembali...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// =====================
// RIWAYAT PARKIR
// =====================
void riwayatParkir() {
    clearScreen();
    cout << "=== RIWAYAT PARKIR ===\n";

    for (auto &d : dataMotor)
        if (d.jamKeluar != -1)
            cout << "[Motor] " << d.plat << " Rp " << d.totalBiaya << endl;

    for (auto &d : dataMobil)
        if (d.jamKeluar != -1)
            cout << "[Mobil] " << d.plat << " Rp " << d.totalBiaya << endl;

    cout << "\nTekan Enter...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// =====================
// MAIN
// =====================
int main() {
    int menu;
    do {
        clearScreen();
        cout << "=== SISTEM PARKIR ===\n";
        cout << "1. Kendaraan Masuk\n";
        cout << "2. Kendaraan Keluar\n";
        cout << "3. Daftar Parkir\n";
        cout << "4. Riwayat\n";
        cout << "5. Keluar\n";
        cout << "Pilih: ";

        if (!(cin >> menu)) {
            clearInput();
            continue;
        }

        switch (menu) {
            case 1: kendaraanMasuk(); break;
            case 2: kendaraanKeluar(); break;
            case 3: daftarParkirAktif(); break;
            case 4: riwayatParkir(); break;
        }
    } while (menu != 5);

    return 0;
}