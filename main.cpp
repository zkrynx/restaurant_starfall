#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
using namespace std;

// ===================== KONSTANTA =====================
const int MAKS_MENU = 10;
const int MAKS_PESANAN = 20;
const int LEBAR_STRUK = 40;                 // lebar tampilan struk
const string FILE_RIWAYAT = "riwayat.txt";

// ===================== STRUCT =====================
struct Menu {
    int id;
    string nama;
    int harga;
};

struct Pesanan {
    int idMenu;
    int jumlah;
};

struct Transaksi {
    int noTransaksi;
    int noMeja;
    int subtotal;
    int diskon;
    int pajak;
    int total;
    int bayar;
    int kembalian;
    time_t waktu;
};

// ===================== DATA GLOBAL (ARRAY) =====================
Menu daftarMenu[MAKS_MENU] = {
    {1, "Nasi Goreng",  20000},
    {2, "Mie Ayam",     15000},
    {3, "Ayam Bakar",   25000},
    {4, "Sate Ayam",    22000},
    {5, "Soto Ayam",    18000},
    {6, "Es Teh",        5000},
    {7, "Es Jeruk",      7000},
    {8, "Kopi Hitam",    8000},
    {9, "Babi Guling",   80000}
};
int jumlahMenu = 9;

Pesanan keranjang[MAKS_PESANAN];
int jumlahPesanan = 0;

string folderStruk = "struk/";              // BARU: folder tujuan file struk

// ===================== FUNGSI BANTU =====================
int bacaInt(string pesan) {
    int x;
    cout << pesan;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Input harus berupa angka!\n" << pesan;
    }
    cin.ignore(1000, '\n');
    return x;
}

// mencari index menu berdasarkan id, -1 jika tidak ditemukan
int cariMenu(int id) {
    for (int i = 0; i < jumlahMenu; i++) {
        if (daftarMenu[i].id == id) {
            return i;
        }
    }
    return -1;
}

// mencari index pesanan berdasarkan id menu, -1 jika belum ada
int cariPesanan(int idMenu) {
    for (int i = 0; i < jumlahPesanan; i++) {
        if (keranjang[i].idMenu == idMenu) {
            return i;
        }
    }
    return -1;
}

// REKURSIF: menjumlahkan harga seluruh pesanan mulai dari index i
int hitungSubtotal(int i) {
    if (i >= jumlahPesanan) {
        return 0;
    }
    int idx = cariMenu(keranjang[i].idMenu);
    return daftarMenu[idx].harga * keranjang[i].jumlah + hitungSubtotal(i + 1);
}

// ===================== FUNGSI BANTU TEKS =====================

// mengubah angka menjadi string tanpa to_string, supaya jalan di compiler lama
string keString(int angka) {
    if (angka == 0) {
        return "0";
    }
    bool negatif = false;
    if (angka < 0) {
        negatif = true;
        angka = -angka;
    }
    string hasil = "";
    while (angka > 0) {
        hasil = char('0' + angka % 10) + hasil;
        angka = angka / 10;
    }
    if (negatif) {
        hasil = "-" + hasil;
    }
    return hasil;
}

string garis(char karakter, int panjang) {
    string hasil = "";
    for (int i = 0; i < panjang; i++) {
        hasil += karakter;
    }
    return hasil;
}

// teks rata kiri, dipotong atau diberi spasi di kanan sampai pas
string padKanan(string teks, int lebar) {
    if ((int)teks.length() > lebar) {
        teks = teks.substr(0, lebar);
    }
    while ((int)teks.length() < lebar) {
        teks += ' ';
    }
    return teks;
}

// teks rata kanan, diberi spasi di kiri sampai pas
string padKiri(string teks, int lebar) {
    while ((int)teks.length() < lebar) {
        teks = " " + teks;
    }
    return teks;
}

string rataTengah(string teks, int lebar) {
    int sisa = lebar - (int)teks.length();
    if (sisa <= 0) {
        return teks;
    }
    return garis(' ', sisa / 2) + teks;
}

// nomor 4 digit: 7 menjadi "0007"
string formatNomor(int nomor) {
    string teks = keString(nomor);
    while (teks.length() < 4) {
        teks = "0" + teks;
    }
    return teks;
}

string formatWaktu(time_t waktu) {
    char buffer[30];
    strftime(buffer, sizeof(buffer), "%d-%m-%Y %H:%M:%S", localtime(&waktu));
    return string(buffer);
}

// ===================== FITUR TAMPILAN =====================
void tampilMenu() {
    cout << "\n===== DAFTAR MENU =====\n";
    for (int i = 0; i < jumlahMenu; i++) {
        cout << daftarMenu[i].id << ". " << daftarMenu[i].nama
             << " - Rp" << daftarMenu[i].harga << endl;
    }
}

void tampilPesanan() {
    cout << "\n===== PESANAN ANDA =====\n";
    if (jumlahPesanan == 0) {
        cout << "(belum ada pesanan)\n";
        return;
    }
    for (int i = 0; i < jumlahPesanan; i++) {
        int idx = cariMenu(keranjang[i].idMenu);
        int harga = daftarMenu[idx].harga;
        cout << i + 1 << ". " << daftarMenu[idx].nama
             << " x" << keranjang[i].jumlah
             << " = Rp" << harga * keranjang[i].jumlah << endl;
    }
    cout << "Subtotal: Rp" << hitungSubtotal(0) << endl;
}

// ===================== FITUR PESAN =====================
void tambahPesanan() {
    char lagi;
    do {
        tampilMenu();
        int id = bacaInt("Pilih nomor menu: ");
        int idx = cariMenu(id);

        if (idx == -1) {
            cout << "Menu tidak ditemukan!\n";
        } else {
            int jumlah = bacaInt("Jumlah: ");
            if (jumlah <= 0) {
                cout << "Jumlah harus lebih dari 0!\n";
            } else {
                int ada = cariPesanan(id);
                if (ada != -1) {
                    keranjang[ada].jumlah += jumlah;
                } else if (jumlahPesanan < MAKS_PESANAN) {
                    keranjang[jumlahPesanan].idMenu = id;
                    keranjang[jumlahPesanan].jumlah = jumlah;
                    jumlahPesanan++;
                } else {
                    cout << "Pesanan sudah penuh!\n";
                    return;
                }
                cout << daftarMenu[idx].nama << " ditambahkan.\n";
            }
        }

        cout << "Tambah menu lagi? (y/n): ";
        cin >> lagi;
        cin.ignore(1000, '\n');
    } while (lagi == 'y' || lagi == 'Y');
}

// POINTER: mengubah data satu pesanan secara langsung lewat alamatnya
void ubahItem(Pesanan *p) {
    tampilMenu();
    int idBaru = bacaInt("Menu pengganti (nomor): ");
    if (cariMenu(idBaru) == -1) {
        cout << "Menu tidak ditemukan, perubahan dibatalkan.\n";
        return;
    }
    int jumlahBaru = bacaInt("Jumlah baru (0 = hapus): ");
    if (jumlahBaru < 0) {
        cout << "Jumlah tidak valid, perubahan dibatalkan.\n";
        return;
    }
    p->idMenu = idBaru;
    p->jumlah = jumlahBaru;
}

void hapusPesanan(int index) {
    for (int i = index; i < jumlahPesanan - 1; i++) {
        keranjang[i] = keranjang[i + 1];
    }
    jumlahPesanan--;
}

void ubahPesanan() {
    if (jumlahPesanan == 0) {
        cout << "\nBelum ada pesanan yang bisa diubah.\n";
        return;
    }
    tampilPesanan();
    int no = bacaInt("Nomor pesanan yang diubah: ");
    if (no < 1 || no > jumlahPesanan) {
        cout << "Nomor pesanan tidak valid!\n";
        return;
    }

    Pesanan *p = &keranjang[no - 1];
    ubahItem(p);

    if (p->jumlah == 0) {
        hapusPesanan(no - 1);
        cout << "Pesanan dihapus.\n";
    } else {
        cout << "Pesanan berhasil diubah.\n";
    }
}

// ===================== FILE: FOLDER STRUK (BARU) =====================

// Mengecek apakah folder "struk" ada dengan mencoba menulis satu file di dalamnya.
// C++ standar tidak punya perintah membuat folder, jadi folder dibuat manual.
bool folderStrukAda() {
    ofstream tes("struk/info.txt");
    if (!tes.is_open()) {
        return false;
    }
    tes << "Folder ini berisi file struk pesanan restoran." << endl;
    tes.close();
    return true;
}

// Jika folder ada, struk disimpan di sana. Jika tidak, disimpan di folder program.
void siapkanFolderStruk() {
    if (folderStrukAda()) {
        folderStruk = "struk/";
    } else {
        folderStruk = "";
    }
}

// ===================== FILE: STRUK =====================

// Nama file: struk_NOMOR.txt, contoh: struk_0001.txt
// Nomor transaksi menjamin nama file selalu unik.
string namaFileStruk(int nomor) {
    return "struk_" + formatNomor(nomor) + ".txt";
}

// Menulis struk ke "out". out bisa cout (layar) atau ofstream (file).
void cetakStruk(ostream &out, const Transaksi &t) {
    out << garis('=', LEBAR_STRUK) << endl;
    out << rataTengah("RESTORAN STARFALL", LEBAR_STRUK) << endl;
    out << rataTengah("STRUK PEMBAYARAN", LEBAR_STRUK) << endl;
    out << garis('=', LEBAR_STRUK) << endl;
    out << "No. Transaksi : " << formatNomor(t.noTransaksi) << endl;
    out << "Waktu         : " << formatWaktu(t.waktu) << endl;
    out << "Meja          : " << t.noMeja << endl;
    out << garis('-', LEBAR_STRUK) << endl;

    out << padKanan("Menu", 16) << padKiri("Qty", 4)
        << padKiri("Harga", 9) << padKiri("Subtotal", 11) << endl;
    out << garis('-', LEBAR_STRUK) << endl;
    for (int i = 0; i < jumlahPesanan; i++) {
        int idx = cariMenu(keranjang[i].idMenu);
        int harga = daftarMenu[idx].harga;
        out << padKanan(daftarMenu[idx].nama, 16)
            << padKiri(keString(keranjang[i].jumlah), 4)
            << padKiri(keString(harga), 9)
            << padKiri(keString(harga * keranjang[i].jumlah), 11) << endl;
    }
    out << garis('-', LEBAR_STRUK) << endl;

    out << padKanan("Subtotal", 24) << padKiri("Rp" + keString(t.subtotal), 16) << endl;
    out << padKanan("Diskon", 24) << padKiri("Rp" + keString(t.diskon), 16) << endl;
    out << padKanan("Pajak 10%", 24) << padKiri("Rp" + keString(t.pajak), 16) << endl;
    out << padKanan("TOTAL", 24) << padKiri("Rp" + keString(t.total), 16) << endl;
    out << padKanan("Tunai", 24) << padKiri("Rp" + keString(t.bayar), 16) << endl;
    out << padKanan("Kembalian", 24) << padKiri("Rp" + keString(t.kembalian), 16) << endl;
    out << garis('=', LEBAR_STRUK) << endl;
    out << rataTengah("Terima kasih atas kunjungan Anda", LEBAR_STRUK) << endl;
}

// Membuat satu file struk baru di folder struk. Mengembalikan true jika berhasil.
bool simpanStruk(const Transaksi &t) {
    string lokasi = folderStruk + namaFileStruk(t.noTransaksi);
    ofstream file(lokasi.c_str());
    if (!file.is_open()) {
        return false;
    }
    cetakStruk(file, t);
    file.close();
    return !file.fail();
}

// ===================== FILE: RIWAYAT =====================

// nomor transaksi berikutnya = jumlah baris di file riwayat + 1
int hitungNomorTransaksi() {
    ifstream file(FILE_RIWAYAT.c_str());
    int jumlahBaris = 0;
    string baris;
    if (file.is_open()) {
        while (getline(file, baris)) {
            if (!baris.empty()) {
                jumlahBaris++;
            }
        }
        file.close();
    }
    return jumlahBaris + 1;
}

bool simpanRiwayat(const Transaksi &t) {
    ofstream file(FILE_RIWAYAT.c_str(), ios::app);
    if (!file.is_open()) {
        return false;
    }

    file << "No " << formatNomor(t.noTransaksi)
         << " | " << formatWaktu(t.waktu)
         << " | Meja " << t.noMeja
         << " | Subtotal " << t.subtotal
         << " | Diskon " << t.diskon
         << " | Pajak " << t.pajak
         << " | Total " << t.total
         << " | Bayar " << t.bayar
         << " | Kembali " << t.kembalian << endl;
    file.close();
    return !file.fail();
}

void lihatRiwayat() {
    ifstream file(FILE_RIWAYAT.c_str());
    cout << "\n===== RIWAYAT TRANSAKSI =====\n";
    if (!file.is_open()) {
        cout << "(belum ada riwayat)\n";
        return;
    }

    string baris;
    int jumlah = 0;
    while (getline(file, baris)) {
        cout << baris << endl;
        jumlah++;
    }
    file.close();

    if (jumlah == 0) {
        cout << "(belum ada riwayat)\n";
    }
}

// Membaca ulang struk yang sudah tersimpan di folder struk.
void lihatStruk() {
    siapkanFolderStruk();
    int no = bacaInt("Nomor transaksi (0 = batal): ");
    if (no <= 0) {
        return;
    }
    string lokasi = folderStruk + namaFileStruk(no);
    ifstream file(lokasi.c_str());
    if (!file.is_open()) {
        cout << "File " << lokasi << " tidak ditemukan.\n";
        return;
    }
    cout << endl;
    string baris;
    while (getline(file, baris)) {
        cout << baris << endl;
    }
    file.close();
}

// ===================== PEMBAYARAN =====================
void bayar() {
    if (jumlahPesanan == 0) {
        cout << "\nBelum ada pesanan!\n";
        return;
    }

    Transaksi t;
    t.noMeja = bacaInt("Nomor meja: ");
    if (t.noMeja <= 0) {
        cout << "Nomor meja tidak valid!\n";
        return;
    }

    t.subtotal = hitungSubtotal(0);

    // KONDISIONAL: diskon 10% jika subtotal >= 100000
    if (t.subtotal >= 100000) {
        t.diskon = t.subtotal / 10;
    } else {
        t.diskon = 0;
    }
    t.pajak = (t.subtotal - t.diskon) * 10 / 100;
    t.total = t.subtotal - t.diskon + t.pajak;

    tampilPesanan();
    cout << "Diskon  : Rp" << t.diskon << endl;
    cout << "Pajak 10%: Rp" << t.pajak << endl;
    cout << "TOTAL   : Rp" << t.total << endl;

    // VALIDASI PEMBAYARAN (looping sampai uang cukup)
    while (true) {
        t.bayar = bacaInt("Uang bayar (0 = batal): ");
        if (t.bayar == 0) {
            cout << "Pembayaran dibatalkan.\n";
            return;
        }
        if (t.bayar < t.total) {
            cout << "Uang kurang Rp" << t.total - t.bayar << ", coba lagi.\n";
        } else {
            break;
        }
    }

    t.kembalian = t.bayar - t.total;
    t.waktu = time(0);
    t.noTransaksi = hitungNomorTransaksi();

    cout << "\nPembayaran berhasil! Kembalian: Rp" << t.kembalian << endl;

    // 1. struk tampil di layar
    cout << endl;
    cetakStruk(cout, t);

    // 2. struk disimpan ke folder struk
    siapkanFolderStruk();                   // cek ulang, siapa tahu folder baru dibuat
    if (simpanStruk(t)) {
        cout << "\nStruk tersimpan di: " << folderStruk
             << namaFileStruk(t.noTransaksi) << endl;
        if (folderStruk.empty()) {
            cout << "(Folder 'struk' tidak ditemukan, jadi struk disimpan di folder program.)\n";
        }
    } else {
        cout << "\nPeringatan: struk gagal disimpan ke file!\n";
    }

    // 3. riwayat ditambah ke riwayat.txt
    if (simpanRiwayat(t)) {
        cout << "Riwayat tersimpan di: " << FILE_RIWAYAT << endl;
    } else {
        cout << "Peringatan: riwayat gagal disimpan ke file!\n";
    }

    // pesanan dikosongkan SETELAH struk dan riwayat tersimpan
    jumlahPesanan = 0;
}

// ===================== MAIN =====================
int main() {
    int pilihan;

    siapkanFolderStruk();
    if (folderStruk.empty()) {
        cout << "PERINGATAN: folder 'struk' belum ada.\n";
        cout << "Buat folder bernama struk di dalam folder program ini.\n";
        cout << "Selama folder belum ada, struk disimpan di folder program.\n";
    }

    do {
        cout << "\n===== KASIR RESTORAN STARFALL =====\n";
        cout << "1. Tambah pesanan\n";
        cout << "2. Lihat pesanan\n";
        cout << "3. Ubah pesanan\n";
        cout << "4. Bayar\n";
        cout << "5. Riwayat transaksi\n";
        cout << "6. Lihat struk tersimpan\n";
        cout << "0. Keluar\n";
        pilihan = bacaInt("Pilih: ");

        if (pilihan == 1) {
            tambahPesanan();
        } else if (pilihan == 2) {
            tampilPesanan();
        } else if (pilihan == 3) {
            ubahPesanan();
        } else if (pilihan == 4) {
            bayar();
        } else if (pilihan == 5) {
            lihatRiwayat();
        } else if (pilihan == 6) {
            lihatStruk();
        } else if (pilihan == 0) {
            cout << "Terima kasih!\n";
        } else {
            cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 0);

    return 0;
}