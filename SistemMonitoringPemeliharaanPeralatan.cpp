#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>

using namespace std;

const int maxAlat = 100;
const int maxRiwayat = 150;
const char* fileAlat = "peralatan.txt";
const char* fileRiwayat = "riwayatpemeliharaan.txt";

struct peralatan 
{
    string kode;
    string nama;
    string lokasi;
    int kondisi;
    int intervalPemeliharaan;
    int hariTerakhir;
    int aktif;
};

struct pemeliharaan
{
    int id;
    string kodeAlat;
    int hari;
    string jenisTindakan;
    double biaya;
    int kondisiSesudah;
};

struct prioritas
{
    int indeksAlat;
    int keterlambatan;
    int skorPrioritas;
    string jenisPrioritas;
};

void bersihkanBuffer()
{
    cin.clear();
    cin.ignore(10000, '\n');
}

int bacaInt(const string& prompt, int minVal, int maxVal)
{
    int nilai;
    while (true)
    {
        cout << prompt;
        if (cin >> nilai)
        {
            if (nilai >= minVal && nilai  <= maxVal)
            {
                bersihkanBuffer();
                return nilai;
            }
            cout << " Input harus di antara " << minVal << " sampai " << maxVal << ".\n";
        } 
        else
        {
            cout << " [ERROR] Input tidak valid (harus berupa angka).\n";
            bersihkanBuffer();
        }
    }
}

double bacaDouble(const string& prompt, double minVal)
{
    double nilai;
    while (true)
    {
        cout << prompt;
        if (cin >> nilai)
        {
            if (nilai >= minVal)
            {
                bersihkanBuffer();
                return nilai;
            }
            cout << " Nilai minimal adalah " << minVal << ".\n";
        }
        else
        {
            cout << " [ERROR] Input tidak valid (harus berupa angka).\n";
            bersihkanBuffer();
        }
    }
}

string bacaString(const string& prompt)
{
    string teks;
    while (true)
    {
        cout << prompt;
        getline(cin, teks);
        if (!teks.empty())
        {
            return teks;
        }
        cout << " [ERROR] Input tidak boleh kosong.\n";
    }
}

string toLowerStr(const string& s)
{
    string hasil = s;
    for (size_t i = 0; i < hasil.size(); ++i)
    {
        if (hasil[i] >= 'A' && hasil[i] <= 'Z')
        {
            hasil[i] = static_cast<char>(hasil[i] - 'A' + 'a');
        }
    }
    return hasil;
}

bool mengandungSubstr(const string& sumber, const string& kataKunci)
{
    string a = toLowerStr(sumber);
    string b = toLowerStr(kataKunci);
    return a.find(b) != string::npos;
}

int cariIndeksAlat(const peralatan daftar [], int jumlah, const string& kode)
{
    for (int i = 0; i < jumlah; ++i)
    {
        if (toLowerStr(daftar[i].kode) == toLowerStr(kode))
        {
            return i;
        }
    }
    return -1;
}

void evaluasiPrioritas(const peralatan& alat, int hariSekarang, int& keterlambatan, int& skor, string& label)
{
    int jadwalBerikutnya = alat.hariTerakhir + alat.intervalPemeliharaan;
    keterlambatan = hariSekarang - jadwalBerikutnya;

    if (alat.kondisi <= 1 || keterlambatan > 7)
    {
        skor = 4;
        label = "Mendesak";
    }
    else if (alat.kondisi == 2 || keterlambatan > 0)
    {
        skor = 3;
        label = "Segera";
    }
    else if (alat.kondisi == 3 || keterlambatan >= -3)
    {
        skor = 2;
        label = "Terjadwal";
    }
    else
    {
        skor = 1;
        label = "Normal";
    }
}

void simpanData(const peralatan daftarAlat[], int jumlahAlat, const pemeliharaan daftarRiwayat[], int jumlahRiwayat)
{
    ofstream outAlat(fileAlat);
    if (outAlat.is_open())
    {
        for (int i = 0; i < jumlahAlat; ++i)
        {
            outAlat << daftarAlat[i].kode << "|"
                    << daftarAlat[i].nama << "|"
                    << daftarAlat[i].lokasi << "|"
                    << daftarAlat[i].kondisi << "|"
                    << daftarAlat[i].intervalPemeliharaan << "|"
                    << daftarAlat[i].hariTerakhir << "|"
                    << daftarAlat[i].aktif << "\n";
        }
        outAlat.close();
    }
    else
    {
        cout << " [ERROR] Gagal membuka " << fileAlat;
    }

    ofstream outRiwayat(fileRiwayat);
    if (outRiwayat.is_open())
    {
        for (int i = 0; i < jumlahRiwayat; ++i)
        {
            outRiwayat << daftarRiwayat[i].id << "|"
                       << daftarRiwayat[i].kodeAlat << "|"
                       << daftarRiwayat[i].hari << "|"
                       << daftarRiwayat[i].jenisTindakan << "|"
                       << fixed << setprecision(2) << daftarRiwayat[i].biaya << "|"
                       << daftarRiwayat[i].kondisiSesudah << "\n";
        }
        outRiwayat.close();
    }
    else
    {
        cout << " [ERROR] Gagal membuka " << fileRiwayat;
    }
}

void bacaData(peralatan daftarAlat[], int& jumlahAlat, pemeliharaan daftarRiwayat[], int& jumlahRiwayat)
{
    jumlahAlat = 0;
    jumlahRiwayat = 0;
    
    ifstream inAlat(fileAlat);
    if (inAlat.is_open())
    {
        string baris;
        while (getline(inAlat, baris) && jumlahAlat < maxAlat)
        {
            if(baris.empty()) continue;
            size_t p1 = baris.find('|');
            size_t p2 = baris.find('|', p1 + 1);
            size_t p3 = baris.find('|', p2 + 1);
            size_t p4 = baris.find('|', p3 + 1);
            size_t p5 = baris.find('|', p4 + 1);
            size_t p6 = baris.find('|', p5 + 1);
            if (p6 == string::npos) continue;

            peralatan a;
            a.kode = baris.substr(0, p1);
            a.nama = baris.substr(p1 + 1, p2 - p1 - 1);
            a.lokasi = baris.substr(p2 + 1, p3 - p2 - 1);
            a.kondisi = stoi(baris.substr(p3 + 1, p4 - p3 - 1));
            a.intervalPemeliharaan = stoi(baris.substr(p4 + 1, p5 - p4 - 1));
            a.hariTerakhir = stoi(baris.substr(p5 + 1, p6 - p5 - 1));
            a.aktif = stoi (baris.substr(p6 + 1));
            daftarAlat[jumlahAlat++] = a;
        }
        inAlat.close();
    }

    ifstream inRiwayat(fileRiwayat);
    if (inRiwayat.is_open())
    {
        string baris;
        while (getline(inRiwayat, baris) && jumlahRiwayat < maxRiwayat)
        {
            if (baris.empty()) continue;
            size_t p1 = baris.find('|');
            size_t p2 = baris.find('|', p1 + 1);
            size_t p3 = baris.find('|', p2 + 1);
            size_t p4 = baris.find('|', p3 + 1);
            size_t p5 = baris.find('|', p4 + 1);
            if (p5 == string::npos) continue;

            pemeliharaan r;
            r.id = stoi(baris.substr(0, p1));
            r.kodeAlat = baris.substr(p1 + 1, p2 - p1 - 1);
            r.hari = stoi(baris.substr(p2 + 1, p3 - p2 - 1));
            r.jenisTindakan = baris.substr(p3 + 1, p4 - p3 - 1);
            r.biaya = stod(baris.substr(p4 + 1, p5 - p4 - 1));
            r.kondisiSesudah = stoi(baris.substr(p5 + 1));
            daftarRiwayat[jumlahRiwayat++] = r;
        }
        inRiwayat.close();
    }
}

void dataUji(peralatan daftarAlat[], int& jumlahAlat, pemeliharaan daftarRiwayat[], int& jumlahRiwayat)
{
    peralatan awal[5] =
    {
        {"PTE01", "Kompresor", "Workshop Gedung A", 2, 30, 5, 1},
        {"PTE02", "Pneumatic Trainer", "Lab Elektronika", 4, 60, 20, 1},
        {"PTE03", "Mesin Bubut CNC", "Workshop Gedung D", 1, 20, 1, 1},
        {"PTE04", "Timbangan Analitik", "Lab Kimia", 3, 45, 10, 1},
        {"PTE05", "Generator Cadangan", "Lab Mesin", 5, 90, 25, 1}
    };
    for (int i = 0; i < 5; ++i)
    {
        daftarAlat[i] = awal[i];
    }
    jumlahAlat = 5;

    pemeliharaan riwayatAwal[3] = 
    {
        {1, "PTE01", 5, "Pembersihan filter", 150000, 4},
        {2, "PTE02", 20, "Servis berkala", 200000, 5},
        {3, "PTE04", 10, "Pengecekan sensor beban", 120000, 5}
    };
    for (int i = 0; i < 3; ++i)
    {
        daftarRiwayat[i] = riwayatAwal[i];
    }
    jumlahRiwayat = 3;

    simpanData(daftarAlat, jumlahAlat, daftarRiwayat, jumlahRiwayat);
    cout << " Data uji berhasil dimuat.\n";
}

void tampilkanAlat(const peralatan daftarAlat[], int jumlahAlat, bool hanyaAktif)
{
    cout << "\n======================================== PERALATAN ========================================\n";
    cout << "-------------------------------------------------------------------------------------------\n";
    cout << left << setw(7) << "Kode"
         << setw(20) << "Nama Alat"
         << setw(20) << "Lokasi"
         << setw(10) << "Kondisi"
         << setw(11) << "Interval"
         << setw(16) << "Hari Terakhir"
         << setw(9) << "Status" << "\n";
    cout << "-------------------------------------------------------------------------------------------\n";

    int tampil = 0;
    for (int i = 0; i < jumlahAlat; ++i)
    {
        if (hanyaAktif && daftarAlat[i].aktif == 0) continue;
        cout << left << setw(7) << daftarAlat[i].kode
             << setw(20) << daftarAlat[i].nama.substr(0, 19)
             << setw(20) << daftarAlat[i].lokasi.substr(0,19)
             << setw(10) << daftarAlat[i].kondisi
             << setw(11) << daftarAlat[i].intervalPemeliharaan
             << setw(16) << daftarAlat[i].hariTerakhir
             << setw(9) << (daftarAlat[i].aktif == 1 ? "Aktif" : "Nonaktif") << "\n";
         tampil++;
    }

    cout << "-------------------------------------------------------------------------------------------\n";

    if (tampil == 0)
    {
        cout << "Belum ada data peralatan yang sesuai.\n";
    }
}

void kelolaDataAlat(peralatan daftarAlat[], int& jumlahAlat, pemeliharaan daftarRiwayat[], int& jumlahRiwayat)
{
    int sub = -1;
    do
    {
        cout << "\n========== Data Peralatan ==========\n";
        cout << " | 1. Tampilkan Semua Alat\n";
        cout << " | 2. Tambah Peralatan Baru\n";
        cout << " | 3. Ubah Data Peralatan\n";
        cout << " | 4. Nonaktifkan / Aktifkan Peralatan\n";
        cout << " | 5. Muat Data Uji\n";
        cout << " | 0. Kembali ke Menu Utama\n";
        sub = bacaInt("Pilih sub-menu: ", 0, 5);

        if (sub == 1)
        {
            tampilkanAlat(daftarAlat, jumlahAlat, false);
        }
        else if (sub == 2)
        {
            if (jumlahAlat >= maxAlat)
            {
                cout << "Kapasitas data peralatan sudah penuh.\n";
                continue;
            }
            peralatan baru;
            bool batal = false;
            cout << "\n========== TAMBAH PERALATAN BARU =========\n";
            while (true)
            {
                baru.kode = bacaString("Masukkan Kode Alat (ketik 0 untuk kembali): ");
                if (baru.kode == "0" || toLowerStr(baru.kode) == "batal")
                {
                    batal = true;
                    cout << "Penambahan peralatan dibatalkan. Kembali ke sub-menu Data Peralatan.\n";
                    break;
                }
                if (cariIndeksAlat(daftarAlat, jumlahAlat, baru.kode) != -1)
                {
                    cout << "[!] Kode alat sudah digunakan. Masukkan kode lain atau ketik 0 untuk kembali.\n";
                }
                else
                {
                    break;
                }
            }

            if (!batal)
            {
                baru.nama = bacaString("Masukkan Nama Alat: ");
                baru.lokasi = bacaString("Masukkan Lokasi: ");
                baru.kondisi = bacaInt("Kondisi alat (1=Rusak Berat - 5=Sangat baik): ", 1, 5);
                baru.intervalPemeliharaan = bacaInt("Interval Pemeliharaan (Hari(1-365)): ", 1, 365);
                baru.hariTerakhir = bacaInt("Hari Pemeliharaan Terakhir: ", 0, 100000);
                baru.aktif = 1;

                daftarAlat[jumlahAlat++] = baru;
                simpanData(daftarAlat, jumlahAlat, daftarRiwayat, jumlahRiwayat);
                cout << "Alat berhasil ditambahkan dan disimpan.\n";
            }
        }
        else if (sub == 3)
        {
            tampilkanAlat(daftarAlat, jumlahAlat, true);

            int idx = -1;
            while (true)
            {
                string kode = bacaString("Masukkan Kode Alat yang akan diubah (ketik 0 untuk kembali): ");
                if (kode == "0" || toLowerStr(kode) == "batal")
                {
                    idx = -1;
                    cout << "Kembali ke sub-menu Data Peralatan.\n";
                    break;
                }

                idx = cariIndeksAlat(daftarAlat, jumlahAlat, kode);
                if (idx == -1)
                {
                    cout << "Kode alat tidak ditemukan. Masukkan kode lain atau ketik 0 untuk kembali.\n";
                }
                else
                {
                    break;
                }
            }

            if (idx != -1)
            {
                cout << "Mengubah data untuk: " << daftarAlat[idx].nama << "\n";
                daftarAlat[idx].nama = bacaString("Nama baru: ");
                daftarAlat[idx].lokasi = bacaString("Lokasi baru: ");
                daftarAlat[idx].kondisi = bacaInt("Kondisi baru (1-5): ", 1, 5);
                daftarAlat[idx].intervalPemeliharaan = bacaInt("Interval baru: ", 1, 365);
                simpanData(daftarAlat, jumlahAlat, daftarRiwayat, jumlahRiwayat);
                cout << "Data alat berhasil diperbarui.\n";
            }
        }
        else if (sub == 4)
        {
            int idx = -1;
            cout << "\n========== NONAKTIFKAN & AKTIFKAN PERALATAN =========\n";
            while (true)
            {
                string kode = bacaString("Masukkan Kode Alat (ketik 0 untuk kembali): ");
                if (kode == "0" || toLowerStr(kode) == "batal")
                {
                    idx = -1;
                    cout << "Kembali ke sub-menu Data Peralatan.\n";
                    break;
                }

                idx = cariIndeksAlat(daftarAlat, jumlahAlat, kode);
                if (idx == -1)
                {
                    cout << "[!] Kode alat tidak ditemukan. Masukkan kode lain atau ketik 0 untuk kembali.\n";
                }
                else
                {
                    break;
                }
            }

            if (idx != -1)
            {
                daftarAlat[idx].aktif = (daftarAlat[idx].aktif == 1) ? 0 : 1;
                simpanData(daftarAlat, jumlahAlat, daftarRiwayat, jumlahRiwayat);
                cout << "Status alat telah diubah menjadi: "
                     << (daftarAlat[idx].aktif == 1 ? "Aktif" : "Nonaktif") << ".\n";
            }
        }
        else if(sub == 5)
        {
            dataUji(daftarAlat, jumlahAlat, daftarRiwayat, jumlahRiwayat);
        }
    } while (sub != 0);
}

void catatPemeliharaan(peralatan daftarAlat[], int jumlahAlat, pemeliharaan daftarRiwayat[], int& jumlahRiwayat)
{
    if (jumlahAlat == 0)
    {
        cout << "Belum ada data peralatan.\n";
        return;
    }
    if (jumlahRiwayat >= maxRiwayat)
    {
        cout << "Kapasitas data riwayat sudah penuh.\n";
        return;
    }

    tampilkanAlat(daftarAlat, jumlahAlat, true);
    int idx = -1;
    while (true)
    {
        string kode = bacaString("Masukkan Kode Alat yang dipelihara (ketik 0 untuk kembali): ");
        if (kode == "0" || toLowerStr(kode) == "batal")
        {
            cout << "Pencatatan pemeliharaan dibatalkan. Kembali ke menu utama.\n";
            return;
        }

        idx = cariIndeksAlat(daftarAlat, jumlahAlat, kode);
        if (idx == -1)
        {
            cout << "Peralatan tidak ditemukan. Masukkan kode lain atau ketik 0 untuk kembali.\n";
        }
        else if (daftarAlat[idx].aktif == 0)
        {
            cout << "Peralatan sedang dalam status nonaktif. Pilih alat aktif atau ketik 0 untuk kembali.\n";
        }
        else
        {
            break;
        }
    }

    int hari = bacaInt("Hari pemeliharaan (minimal " + to_string(daftarAlat[idx].hariTerakhir)+ "): ", daftarAlat[idx].hariTerakhir, 100000);
    string tindakan = bacaString("Jenis tindakan pemeliharaan: ");
    double biaya = bacaDouble("Biaya pemeliharaan (Rp): ", 0.0);
    int kondisiSesudah = bacaInt("Kondisi sesudah pemeliharaan: ", 1, 5);

    int idBaru = (jumlahRiwayat == 0) ? 1 : (daftarRiwayat[jumlahRiwayat - 1].id + 1);
    pemeliharaan r;
    r.id = idBaru;
    r.kodeAlat = daftarAlat[idx].kode;
    r.hari = hari;
    r.jenisTindakan = tindakan;
    r.biaya = biaya;
    r.kondisiSesudah = kondisiSesudah;

    daftarRiwayat[jumlahRiwayat++] = r;
    daftarAlat[idx].kondisi = kondisiSesudah;
    daftarAlat[idx].hariTerakhir = hari;

    simpanData(daftarAlat, jumlahAlat, daftarRiwayat, jumlahRiwayat);
    cout << "Pemeliharaan telah tercatat (ID #" << idBaru << "). Kondisi alat telah diperbarui menjadi " << kondisiSesudah << " dan hari terakhir menjadi " << hari << ".\n";
}

void tampilkanPrioritas(const peralatan daftarAlat[], int jumlahAlat)
{
    if (jumlahAlat == 0)
    {
        cout << "Belum ada data peralatan.\n";
        return;
    }

    int hariSekarang = 0;
    while (true)
    {
        string inputHari = bacaString("Masukkan hari sekarang (angka >= 0, ketik 'batal' untuk kembali): ");
        if (toLowerStr(inputHari) == "batal")
        {
            cout << "Kembali ke menu utama.\n";
            return;
        }

        bool validAngka = !inputHari.empty();
        for (size_t i = 0; i < inputHari.size(); ++i)
        {
            if (inputHari[i] < '0' || inputHari[i] > '9')
            {
                validAngka = false;
                break;
            }
        }

        if (validAngka)
        {
            try
            {
                hariSekarang = stoi(inputHari);
                break;
            }
            catch (...)
            {
                cout << " [ERROR] Angka terlalu besar.\n";
            }
        }
        else
        {
            cout << " [ERROR] Input tidak valid (masukkan angka >= 0 atau ketik 'batal' untuk kembali).\n";
        }
    }

    prioritas daftarPrioritas[maxAlat];
    int n = 0;

    for (int i = 0; i < jumlahAlat; ++i)
    {
        if (daftarAlat[i].aktif == 0) continue;
        prioritas info;
        info.indeksAlat = i;
        evaluasiPrioritas(daftarAlat[i], hariSekarang, info.keterlambatan, info.skorPrioritas, info.jenisPrioritas);
        daftarPrioritas[n++] = info;
    }

    for (int i = 0; i < n - 1; ++i)
    {
        for (int j = 0; j < n - 1 - i; ++j)
        {
            bool tukar = false;
            if (daftarPrioritas[j].skorPrioritas < daftarPrioritas[j + 1].skorPrioritas)
            {
                tukar = true;
            }
            else if (daftarPrioritas[j].skorPrioritas == daftarPrioritas[j + 1].skorPrioritas &&
                     daftarPrioritas[j].keterlambatan < daftarPrioritas[j + 1].keterlambatan)
            {
                tukar = true;
            }
            if (tukar)
            {
                prioritas temp = daftarPrioritas[j];
                daftarPrioritas[j] = daftarPrioritas[j + 1];
                daftarPrioritas[j + 1] = temp;
            }
        }
    }

    cout << "\n========== DAFTAR PRIORITAS PEMELIHARAAN (HARI KE - " << hariSekarang << ") ==========\n";
    cout << "-------------------------------------------------------------------\n";
    cout << left << setw(5) << "No"
         << setw(7) << "Kode"
         << setw(20) << "Nama Alat"
         << setw(10) << "Kondisi"
         << setw(15) << "Selisih Hari"
         << setw(13) << "Prioritas" << "\n";
    cout << "-------------------------------------------------------------------\n";

    for (int i = 0; i < n; ++i)
    {
        const peralatan& a = daftarAlat[daftarPrioritas[i].indeksAlat];
        cout << left << setw(5) << (i + 1)
             << setw(7) << a.kode
             << setw(20) << a.nama.substr(0, 19)
             << setw(10) << a.kondisi
             << setw(15) << daftarPrioritas[i].keterlambatan
             << setw(13) << daftarPrioritas[i].jenisPrioritas << "\n";
    }
    cout << "-------------------------------------------------------------------\n";
}

void cariFilterAlat(const peralatan daftarAlat[], int jumlahAlat)
{
    if (jumlahAlat == 0)
    {
        cout << "Belum ada data peralatan.\n";
        return;
    }

    while (true)
    {
        cout << "\n=== CARI & FILTER PERALATAN ===\n";
        cout << "1. Cari berdasarkan Kode atau Nama\n";
        cout << "2. Filter berdasarkan kondisi alat (1-5)\n";
        cout << "3. Filter berdasarkan Prioritas\n";
        cout << "0. Kembali ke Menu Utama\n";
        int pil = bacaInt("Pilih: ", 0, 3);

        if (pil == 0)
        {
            cout << "Kembali ke menu utama.\n";
            return;
        }

        if (pil == 1)
        {
            string kata = bacaString("Masukkan kode atau nama alat (ketik 'batal' untuk kembali): ");
            if (toLowerStr(kata) == "batal")
            {
                cout << "Kembali ke menu Cari & Filter.\n";
                continue;
            }

            int ketemu = 0;
            for (int i = 0; i < jumlahAlat; ++i)
            {
                if (mengandungSubstr(daftarAlat[i].kode, kata) || mengandungSubstr(daftarAlat[i].nama, kata))
                {
                    cout << " - [" << daftarAlat[i].kode << "] " << daftarAlat[i].nama
                         << " - Lokasi: " << daftarAlat[i].lokasi
                         << " - Kondisi: " << daftarAlat[i].kondisi
                         << " - Status: " << (daftarAlat[i].aktif == 1 ? "Aktif" : "Nonaktif") << "\n";
                    ketemu++;
                }
            }
            if (ketemu == 0)
            {
                cout << "Tidak ada data yang cocok.\n";
            }
        }
        else if (pil == 2)
        {
            int kondisi = 0;
            bool batalSub = false;
            while (true)
            {
                string inputKondisi = bacaString("Masukkan kondisi alat (1-5, ketik 'batal' untuk kembali): ");
                if (toLowerStr(inputKondisi) == "batal")
                {
                    batalSub = true;
                    cout << "Kembali ke menu Cari & Filter.\n";
                    break;
                }

                if (inputKondisi.size() == 1 && inputKondisi[0] >= '1' && inputKondisi[0] <= '5')
                {
                    kondisi = inputKondisi[0] - '0';
                    break;
                }
                else
                {
                    cout << " [ERROR] Input harus angka 1 sampai 5 atau ketik 'batal' untuk kembali.\n";
                }
            }

            if (batalSub) continue;

            int ketemu = 0;
            for (int i = 0; i < jumlahAlat; ++i)
            {
                if (daftarAlat[i].aktif == 1 && daftarAlat[i].kondisi == kondisi)
                {
                    cout << " - [" << daftarAlat[i].kode << "] " << daftarAlat[i].nama
                         << " - Lokasi: " << daftarAlat[i].lokasi
                         << " - Interval: " << daftarAlat[i].intervalPemeliharaan << " hari\n";
                    ketemu++;
                }
            }
            if (ketemu == 0)
            {
                cout << "Tidak ada peralatan aktif dengan kondisi " << kondisi << ".\n";
            }
        }
        else
        {
            int hariSekarang = 0;
            bool batalSub = false;
            while (true)
            {
                string inputHari = bacaString("Masukkan hari sekarang (angka >= 0, ketik 'batal' untuk kembali): ");
                if (toLowerStr(inputHari) == "batal")
                {
                    batalSub = true;
                    cout << "Kembali ke menu Cari & Filter.\n";
                    break;
                }

                bool validAngka = !inputHari.empty();
                for (size_t i = 0; i < inputHari.size(); ++i)
                {
                    if (inputHari[i] < '0' || inputHari[i] > '9')
                    {
                        validAngka = false;
                        break;
                    }
                }

                if (validAngka)
                {
                    try
                    {
                        hariSekarang = stoi(inputHari);
                        break;
                    }
                    catch (...)
                    {
                        cout << " [ERROR] Angka terlalu besar.\n";
                    }
                }
                else
                {
                    cout << " [ERROR] Input tidak valid (masukkan angka >= 0 atau ketik 'batal' untuk kembali).\n";
                }
            }

            if (batalSub) continue;

            string labelFilter;
            string labelCocok;
            while (true)
            {
                labelFilter = bacaString("Masukkan prioritas (Mendesak/Segera/Terjadwal/Normal, ketik 'batal' untuk kembali): ");
                string kecil = toLowerStr(labelFilter);
                if (kecil == "batal")
                {
                    batalSub = true;
                    cout << "Kembali ke menu Cari & Filter.\n";
                    break;
                }

                if (kecil == "mendesak")
                {
                    labelCocok = "Mendesak";
                    break;
                }
                else if (kecil == "segera")
                {
                    labelCocok = "Segera";
                    break;
                }
                else if (kecil == "terjadwal")
                {
                    labelCocok = "Terjadwal";
                    break;
                }
                else if (kecil == "normal")
                {
                    labelCocok = "Normal";
                    break;
                }
                else
                {
                    cout << " [ERROR] Prioritas tidak dikenal. Pilih Mendesak, Segera, Terjadwal, Normal, atau ketik 'batal'.\n";
                }
            }

            if (batalSub) continue;

            int ketemu = 0;
            for (int i = 0; i < jumlahAlat; ++i)
            {
                if (daftarAlat[i].aktif == 0) continue;
                int telat = 0, skor = 0;
                string label;
                evaluasiPrioritas(daftarAlat[i], hariSekarang, telat, skor, label);
                if (label == labelCocok)
                {
                    cout << " - [" << daftarAlat[i].kode << "] " << daftarAlat[i].nama
                         << " - Prioritas: " << label << " - Selisih hari: " << telat << "\n";
                    ketemu++;
                }
            }
            if (ketemu == 0)
            {
                cout << "Tidak ada peralatan aktif dengan prioritas tersebut.\n";
            }
        }
    }
}

void biayaDanStats(const peralatan daftarAlat[], int jumlahAlat, const pemeliharaan daftarRiwayat[], int jumlahRiwayat)
{
    if (jumlahAlat == 0)
    {
        cout << "Belum ada data peralatan.\n";
        return;
    }

    int hariSekarang = bacaInt("Masukkan hari sekarang: ", 0, 100000);
    double totalBiaya = 0.0;
    int totalKondisi = 0;
    int hitungAktif = 0;
    int countMendesak = 0, countSegera = 0, countTerjadwal = 0, countNormal = 0;

    cout << "\n========== BIAYA PEMELIHARAAN PERALATAN ==========\n";
    cout << left << setw(7) << "Kode"
         << setw(20) << "Nama Alat"
         << setw(16) << "Jumlah Riwayat"
         << setw(16) << "Total Biaya (Rp)" << "\n";

    for (int i = 0; i < jumlahAlat; ++i)
    {
        double biayaAlat = 0.0;
        int jumlahRiw = 0;
        for (int j = 0; j < jumlahRiwayat; ++j)
        {
            if (toLowerStr(daftarRiwayat[j].kodeAlat) == toLowerStr(daftarAlat[i].kode))
            {
                biayaAlat += daftarRiwayat[j].biaya;
                jumlahRiw++;
            }
        }
        totalBiaya += biayaAlat;

        cout << left << setw(7) << daftarAlat[i].kode
             << setw(20) << daftarAlat[i].nama.substr(0, 21)
             << setw(16) << jumlahRiw
             << setw(16) << fixed << setprecision(2) << biayaAlat << "\n";

        if (daftarAlat[i].aktif == 1)
        {
            totalKondisi += daftarAlat[i].kondisi;
            hitungAktif++;
            int telat = 0, skor = 0;
            string label;
            evaluasiPrioritas(daftarAlat[i], hariSekarang, telat, skor, label);
            if (label == "Mendesak") countMendesak++;
            else if (label == "Segera") countSegera++;
            else if (label == "Terjadwal") countTerjadwal++;
            else countNormal;
        }
    }
    double rataKondisi = (hitungAktif > 0) ? (static_cast<double>(totalKondisi) / hitungAktif) : 0.0;

    cout << "\n========== STATISTIK PERALATAN ==========\n";
    cout << " | Total biaya pemeliharaan       : Rp " << fixed << setprecision(2) << totalBiaya << "\n";
    cout << " | Rata-rata kondisi alat aktif   : " << fixed << setprecision(2) << rataKondisi << " / 5.00\n";
    cout << " | Sebaran Prioritas (Hari ke-" << hariSekarang << ")    : "
         << " | Mendesak= " << countMendesak << ", Segera= " << countSegera << ", Terjadwal= " << countTerjadwal << ", Normal= " << countNormal << "\n";
}

void menuUtama()
{
    cout << "\n======================================================\n";
    cout << "       SISTEM MONITORING PEMELIHARAAN PERALATAN\n";
    cout << "======================================================\n";
    cout << "1. Data Peralatan\n";
    cout << "2. Catat Pemeliharaan\n";
    cout << "3. Daftar Prioritas Pemeliharaan\n";
    cout << "4. Cari / Filter Peralatan\n";
    cout << "5. Biaya & Laporan Statistik\n";
    cout << "6. Simpan / Baca Ulang File Data\n";
    cout << "0. Keluar\n";
    cout << "======================================================\n";
}

int main()
{
    peralatan daftarAlat[maxAlat];
    pemeliharaan daftarRiwayat[maxRiwayat];
    int jumlahAlat = 0;
    int jumlahRiwayat = 0;

    bacaData(daftarAlat, jumlahAlat, daftarRiwayat, jumlahRiwayat);

    if (jumlahAlat == 0)
    {
        cout << "File data masih kosong.\n";
        int muat = bacaInt("Muat data uji? (1=Ya, 0=Tidak): ", 0, 1);
        if (muat == 1)
        {
            dataUji(daftarAlat, jumlahAlat, daftarRiwayat, jumlahRiwayat);
        }
    }

    int pilihan = -1;
    do
    {
        menuUtama();
        pilihan = bacaInt("Pilih menu: ", 0, 6);

        switch(pilihan)
        {
            case 1:
                kelolaDataAlat(daftarAlat, jumlahAlat, daftarRiwayat, jumlahRiwayat);
                break;
            case 2:
                catatPemeliharaan(daftarAlat, jumlahAlat, daftarRiwayat, jumlahRiwayat);
                break;
            case 3:
                tampilkanPrioritas(daftarAlat, jumlahAlat);
                break;
            case 4:
                cariFilterAlat(daftarAlat, jumlahAlat);
                break;
            case 5:
                biayaDanStats(daftarAlat, jumlahAlat, daftarRiwayat, jumlahRiwayat);
                break;
            case 6:
            {
                int aksi = bacaInt("1=Simpan ke File, 2=Baca ulang dari file, 0=Kembali: ", 0, 2);
                if (aksi == 1)
                {
                    simpanData(daftarAlat, jumlahAlat, daftarRiwayat, jumlahRiwayat);
                    cout << "Data berhasil disimpan.\n";
                }
                else if (aksi == 2)
                {
                    bacaData(daftarAlat, jumlahAlat, daftarRiwayat, jumlahRiwayat);
                    cout << "Data berhasil dimuat ulang (" << jumlahAlat << " alat, " << jumlahRiwayat << " riwayat).\n";
                }
                else
                {
                    cout << "Kembali ke menu utama.\n";
                }
                break;
            }
            case 0:
                simpanData(daftarAlat, jumlahAlat, daftarRiwayat, jumlahRiwayat);
                cout << "Data tersimpan.\n";
                break;
        }
    } while (pilihan != 0);

    return 0;
}