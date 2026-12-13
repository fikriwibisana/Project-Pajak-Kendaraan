#include "pajak.h"

void createList(ListPemilik &L) {
    L.first = nullptr;
    L.last = nullptr;
}

// 1. PENGELOLAAN PARENT LIST (PEMILIK)

adrPemilik createParent(string nik, string nama, string alamat) {
    adrPemilik p = new ElmPemilik;
    p->info.nik = nik;
    p->info.nama = nama;
    p->info.alamat = alamat;
    p->next = nullptr;
    p->prev = nullptr;
    p->firstKendaraan = nullptr;
    return p;
}

void insertParent(ListPemilik &L, adrPemilik p) {
    if (p == nullptr) return;

    if (L.first == nullptr) {
        L.first = p;
        L.last = p;
    } else {
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
}

adrPemilik findParent(ListPemilik L, string nik) {
    adrPemilik bantu = L.first;
    while (bantu != nullptr) {
        if (bantu->info.nik == nik) {
            return bantu;
        }
        bantu = bantu->next;
    }
    return nullptr;
}

void deleteParent(ListPemilik &L, string nik) {
    if (L.first == nullptr) {
        cout << "[Info] List pemilik masih kosong.\n";
        return;
    }

    adrPemilik target = findParent(L, nik);
    if (target == nullptr) {
        cout << "[Info] Pemilik dengan NIK " << nik << " tidak ditemukan.\n";
        return;
    }
    adrKendaraan k = target->firstKendaraan;
    while (k != nullptr) {
        adrKendaraan hapusK = k;
        k = k->next;
        delete hapusK;
    }
    target->firstKendaraan = nullptr;
    if (target == L.first && target == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    } else if (target == L.first) {
        L.first = target->next;
        L.first->prev = nullptr;
    } else if (target == L.last) {
        L.last = target->prev;
        L.last->next = nullptr;
    } else {
        target->prev->next = target->next;
        target->next->prev = target->prev;
    }

    delete target;
    cout << "[Sukses] Data pemilik dengan NIK " << nik << " beserta kendaraannya berhasil dihapus.\n";
}

void printParent(ListPemilik L) {
    if (L.first == nullptr) {
        cout << "[Info] Data pemilik masih kosong.\n";
        return;
    }

    cout << "\n=== DAFTAR PEMILIK KENDARAAN (PARENT) ===\n";
    adrPemilik p = L.first;
    int no = 1;
    while (p != nullptr) {
        cout << no << ". NIK: " << p->info.nik
             << " | Nama: " << p->info.nama
             << " | Alamat: " << p->info.alamat << "\n";
        p = p->next;
        no++;
    }
}

// 2. PENGELOLAAN CHILD LIST (KENDARAAN)

adrKendaraan createChild(string plat, string jenis, int tahun, long long pajak) {
    adrKendaraan k = new ElmKendaraan;
    k->info.plat = plat;
    k->info.jenis = jenis;
    k->info.tahun = tahun;
    k->info.pajak = pajak;
    k->next = nullptr;
    return k;
}

void insertChild(adrPemilik parent, adrKendaraan k) {
    if (parent == nullptr || k == nullptr) return;

    if (parent->firstKendaraan == nullptr) {
        parent->firstKendaraan = k;
    } else {
        adrKendaraan bantu = parent->firstKendaraan;
        while (bantu->next != nullptr) {
            bantu = bantu->next;
        }
        bantu->next = k;
    }
}

adrKendaraan findChild(adrPemilik parent, string plat) {
    if (parent == nullptr) return nullptr;

    adrKendaraan bantu = parent->firstKendaraan;
    while (bantu != nullptr) {
        if (bantu->info.plat == plat) {
            return bantu;
        }
        bantu = bantu->next;
    }
    return nullptr;
}

void deleteChild(adrPemilik parent, string plat) {
    if (parent == nullptr) {
        cout << "[Info] Data pemilik tidak valid.\n";
        return;
    }

    if (parent->firstKendaraan == nullptr) {
        cout << "[Info] Pemilik ini belum memiliki data kendaraan.\n";
        return;
    }

    adrKendaraan curr = parent->firstKendaraan;
    adrKendaraan prev = nullptr;

    while (curr != nullptr && curr->info.plat != plat) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "[Info] Kendaraan dengan plat " << plat << " tidak ditemukan pada pemilik ini.\n";
        return;
    }
    if (prev == nullptr) {
        parent->firstKendaraan = curr->next;
    } else {
        prev->next = curr->next;
    }

    delete curr;
    cout << "[Sukses] Kendaraan dengan plat " << plat << " berhasil dihapus.\n";
}

void printChild(adrPemilik parent) {
    if (parent == nullptr) {
        cout << "[Info] Data pemilik tidak ditemukan.\n";
        return;
    }

    if (parent->firstKendaraan == nullptr) {
        cout << "   -> Belum memiliki kendaraan terdaftar.\n";
        return;
    }

    adrKendaraan k = parent->firstKendaraan;
    int no = 1;
    while (k != nullptr) {
        cout << "   " << no << ". Plat: " << k->info.plat
             << " | Jenis: " << k->info.jenis
             << " | Tahun: " << k->info.tahun
             << " | Pajak: Rp" << k->info.pajak << "\n";
        k = k->next;
        no++;
    }
}

// 3. TAMPIL KESELURUHAN & FITUR TAMBAHAN

int hitungJumlahKendaraan(adrPemilik parent) {
    if (parent == nullptr) return 0;
    int jumlah = 0;
    adrKendaraan k = parent->firstKendaraan;
    while (k != nullptr) {
        jumlah++;
        k = k->next;
    }
    return jumlah;
}

long long hitungTotalPajak(adrPemilik parent) {
    if (parent == nullptr) return 0;
    long long total = 0;
    adrKendaraan k = parent->firstKendaraan;
    while (k != nullptr) {
        total += k->info.pajak;
        k = k->next;
    }
    return total;
}

void printAll(ListPemilik L) {
    if (L.first == nullptr) {
        cout << "\n[Info] Struktur MLL masih kosong (belum ada data pemilik).\n";
        return;
    }

    cout << "\n======================================================\n";
    cout << "     DATA LENGKAP PEMILIK & PAJAK KENDARAAN (MLL)\n";
    cout << "======================================================\n";

    adrPemilik p = L.first;
    int no = 1;
    while (p != nullptr) {
        cout << "Pemilik #" << no << "\n";
        cout << "NIK    : " << p->info.nik << "\n";
        cout << "Nama   : " << p->info.nama << "\n";
        cout << "Alamat : " << p->info.alamat << "\n";
        cout << "Daftar Kendaraan (" << hitungJumlahKendaraan(p) << " unit):\n";
        printChild(p);
        cout << "Total Pajak Tahunan: Rp" << hitungTotalPajak(p) << "\n";
        cout << "------------------------------------------------------\n";
        p = p->next;
        no++;
    }
}
