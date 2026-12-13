#include "pajak.h"

// percobaan (otomatis ke isi)
void muatDataUji(ListPemilik &L) {
    adrPemilik p1 = createParent("3273010101010001", "Rizky Pratama", "Jl. Buah Batu No. 45, Bandung");
    adrPemilik p2 = createParent("3273020202020002", "Nadia Kusuma", "Jl. Sukajadi No. 12, Bandung");
    adrPemilik p3 = createParent("3273030303030003", "Dimas Saputra", "Jl. Dago Asri No. 8, Bandung");

    insertParent(L, p1);
    insertParent(L, p2);
    insertParent(L, p3);
    insertChild(p1, createChild("D 4321 ZAB", "Mobil", 2021, 2750000));
    insertChild(p1, createChild("D 8812 MNO", "Motor", 2023, 450000));
    insertChild(p2, createChild("D 1904 KLP", "Motor", 2022, 620000));
    insertChild(p2, createChild("D 7710 RST", "Mobil", 2019, 2100000));
    insertChild(p2, createChild("D 3321 UVW", "Motor", 2020, 380000));

    cout << "[Sukses] Data uji awal (3 Pemilik & 5 Kendaraan) berhasil dimuat.\n";
}

int main() {
    ListPemilik L;
    createList(L);

    int pilihan;
    do {
        cout << "\n=== SISTEM PENDATAAN PEMILIK & PAJAK KENDARAAN (MLL) ===\n";
        cout << "1. Tambah Data Pemilik (insertParent)\n";
        cout << "2. Tampilkan Daftar Pemilik Saja (printParent)\n";
        cout << "3. Cari Data Pemilik berdasarkan NIK (findParent)\n";
        cout << "4. Hapus Data Pemilik berdasarkan NIK (deleteParent)\n";
        cout << "5. Tambah Kendaraan & Pajak ke Pemilik (insertChild)\n";
        cout << "6. Tampilkan Kendaraan Milik Pemilik Tertentu (printChild)\n";
        cout << "7. Cari Kendaraan berdasarkan Plat Nomor (findChild)\n";
        cout << "8. Hapus Kendaraan dari Pemilik (deleteChild)\n";
        cout << "9. Tampilkan Seluruh Struktur MLL (printAll)\n";
        cout << "10. Muat Data Uji Otomatis (3 Parent & 5 Child)\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) {
            string nik, nama, alamat;
            cout << "Masukkan NIK    : ";
            getline(cin, nik);
            if (findParent(L, nik) != nullptr) {
                cout << "[Info] NIK sudah terdaftar!\n";
            } else {
                cout << "Masukkan Nama   : ";
                getline(cin, nama);
                cout << "Masukkan Alamat : ";
                getline(cin, alamat);
                insertParent(L, createParent(nik, nama, alamat));
                cout << "[Sukses] Pemilik berhasil ditambahkan.\n";
            }
        }
        else if (pilihan == 2) {
            printParent(L);
        }
        else if (pilihan == 3) {
            string nik;
            cout << "Masukkan NIK yang dicari: ";
            getline(cin, nik);
            adrPemilik p = findParent(L, nik);
            if (p == nullptr) {
                cout << "[Info] Pemilik dengan NIK " << nik << " tidak ditemukan.\n";
            } else {
                cout << "[Ditemukan] NIK: " << p->info.nik
                     << " | Nama: " << p->info.nama
                     << " | Alamat: " << p->info.alamat
                     << " | Jumlah Kendaraan: " << hitungJumlahKendaraan(p)
                     << " | Total Pajak: Rp" << hitungTotalPajak(p) << "\n";
            }
        }
        else if (pilihan == 4) {
            string nik;
            cout << "Masukkan NIK pemilik yang akan dihapus: ";
            getline(cin, nik);
            deleteParent(L, nik);
        }
        else if (pilihan == 5) {
            string nik, plat, jenis;
            int tahun;
            long long pajak;
            cout << "Masukkan NIK Pemilik : ";
            getline(cin, nik);
            adrPemilik p = findParent(L, nik);
            if (p == nullptr) {
                cout << "[Info] Pemilik tidak ditemukan.\n";
            } else {
                cout << "Plat Nomor           : ";
                getline(cin, plat);
                if (findChild(p, plat) != nullptr) {
                    cout << "[Info] Plat nomor tersebut sudah terdaftar pada pemilik ini!\n";
                } else {
                    cout << "Jenis (Motor/Mobil)  : ";
                    getline(cin, jenis);
                    cout << "Tahun Kendaraan      : ";
                    cin >> tahun;
                    cout << "Nilai Pajak (Rp)     : ";
                    cin >> pajak;
                    cin.ignore();
                    insertChild(p, createChild(plat, jenis, tahun, pajak));
                    cout << "[Sukses] Kendaraan berhasil ditambahkan ke " << p->info.nama << ".\n";
                }
            }
        }
        else if (pilihan == 6) {
            string nik;
            cout << "Masukkan NIK Pemilik: ";
            getline(cin, nik);
            adrPemilik p = findParent(L, nik);
            if (p == nullptr) {
                cout << "[Info] Pemilik tidak ditemukan.\n";
            } else {
                cout << "Kendaraan milik " << p->info.nama << ":\n";
                printChild(p);
                cout << "Total Pajak: Rp" << hitungTotalPajak(p) << "\n";
            }
        }
        else if (pilihan == 7) {
            string nik, plat;
            cout << "Masukkan NIK Pemilik  : ";
            getline(cin, nik);
            adrPemilik p = findParent(L, nik);
            if (p == nullptr) {
                cout << "[Info] Pemilik tidak ditemukan.\n";
            } else {
                cout << "Masukkan Plat Nomor   : ";
                getline(cin, plat);
                adrKendaraan k = findChild(p, plat);
                if (k == nullptr) {
                    cout << "[Info] Kendaraan dengan plat " << plat << " tidak ditemukan.\n";
                } else {
                    cout << "[Ditemukan] Plat: " << k->info.plat
                         << " | Jenis: " << k->info.jenis
                         << " | Tahun: " << k->info.tahun
                         << " | Pajak: Rp" << k->info.pajak << "\n";
                }
            }
        }
        else if (pilihan == 8) {
            string nik, plat;
            cout << "Masukkan NIK Pemilik  : ";
            getline(cin, nik);
            adrPemilik p = findParent(L, nik);
            if (p == nullptr) {
                cout << "[Info] Pemilik tidak ditemukan.\n";
            } else {
                cout << "Masukkan Plat Nomor yang akan dihapus: ";
                getline(cin, plat);
                deleteChild(p, plat);
            }
        }
        else if (pilihan == 9) {
            printAll(L);
        }
        else if (pilihan == 10) {
            muatDataUji(L);
        }
        else if (pilihan == 0) {
            cout << "Program selesai.\n";
        }
        else {
            cout << "[Info] Pilihan tidak tersedia.\n";
        }

    } while (pilihan != 0);

    return 0;
}
