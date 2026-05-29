#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

struct Mahasiswa {
    string nim;
    string nama;
    double tugas, uts, uas, nilaiAkhir;
    char grade;
};

double hitungNilaiAkhirRekursi(double komponen[], int n) {
    if (n <= 0) return 0;
    return komponen[n - 1] + hitungNilaiAkhirRekursi(komponen, n - 1);
}

char tentukanGrade(double na) {
    if (na >= 80) return 'A';
    if (na >= 70) return 'B';
    if (na >= 60) return 'C';
    if (na >= 50) return 'D';
    return 'E';
}

bool bacaFileData(Mahasiswa mhs[], int &jumlah, double &totalNilai) {
    ifstream fileInput("data_mahasiswa.txt");
    if (!fileInput) {
        cout << "Error: File data_mahasiswa.txt tidak ditemukan!\n";
        return false; 
    }

    while (fileInput >> mhs[jumlah].nim >> mhs[jumlah].nama >> mhs[jumlah].tugas >> mhs[jumlah].uts >> mhs[jumlah].uas) {
        double komponen[3] = { mhs[jumlah].tugas * 0.3, mhs[jumlah].uts * 0.3, mhs[jumlah].uas * 0.4 };
        
        mhs[jumlah].nilaiAkhir = hitungNilaiAkhirRekursi(komponen, 3);
        mhs[jumlah].grade = tentukanGrade(mhs[jumlah].nilaiAkhir);

        totalNilai += mhs[jumlah].nilaiAkhir;
        jumlah++;
    }
    fileInput.close();
    return true; 
}

void simpanFileData(Mahasiswa mhs[], int jumlah) {
    ofstream fileOutput("hasil_analisis_nilai.txt");
    if (!fileOutput) {
        cout << "Error: Gagal membuat file hasil_analisis_nilai.txt!\n";
        return;
    }

    fileOutput << "===============================================================\n";
    fileOutput << "NIM\tNama\tTugas\tUTS\tUAS\tNilai Akhir\tGrade\n";
    fileOutput << "===============================================================\n";
    for (int i = 0; i < jumlah; i++) {
        fileOutput << mhs[i].nim << "\t" 
                   << mhs[i].nama << "\t" 
                   << mhs[i].tugas << "\t" 
                   << mhs[i].uts << "\t" 
                   << mhs[i].uas << "\t" 
                   << fixed << setprecision(2) << mhs[i].nilaiAkhir << "\t\t" 
                   << mhs[i].grade << "\n";
    }
    fileOutput.close();
    cout << "Analisis data selesai. Hasil disimpan ke 'hasil_analisis_nilai.txt'\n";
}

void cariMahasiswaNIM(Mahasiswa mhs[], int jumlah, string cariNIM) {
    for (int i = 0; i < jumlah; i++) {
        if (mhs[i].nim == cariNIM) {
            cout << "\n--- Data Mahasiswa Ditemukan ---" << endl;
            cout << "NIM         : " << mhs[i].nim << endl;
            cout << "Nama        : " << mhs[i].nama << endl;
            cout << "Nilai Akhir : " << mhs[i].nilaiAkhir << endl;
            cout << "Grade       : " << mhs[i].grade << endl;
            return;
        }
    }
    cout << "\nMahasiswa dengan NIM " << cariNIM << " tidak ditemukan.\n";
}

void cariNilaiTerendah(Mahasiswa mhs[], int jumlah) {
    if (jumlah == 0) return;
    
    int indeksTerkecil = 0;
    for (int i = 1; i < jumlah; i++) {
        if (mhs[i].nilaiAkhir < mhs[indeksTerkecil].nilaiAkhir) {
            indeksTerkecil = i;
        }
    }
    cout << "\n--- Mahasiswa Nilai Akhir Terendah ---" << endl;
    cout << "NIM         : " << mhs[indeksTerkecil].nim << endl;
    cout << "Nama        : " << mhs[indeksTerkecil].nama << endl;
    cout << "Nilai Akhir : " << mhs[indeksTerkecil].nilaiAkhir << endl;
    cout << "Grade       : " << mhs[indeksTerkecil].grade << endl;
}

int main() {
    Mahasiswa mhs[100];
    int jumlahMhs = 0;
    double totalNilaiAkhir = 0;

    if (!bacaFileData(mhs, jumlahMhs, totalNilaiAkhir)) {
        return 1; 
    }

    simpanFileData(mhs, jumlahMhs);

    int pilihan;
    do {
        cout << "\n=== MENU ANALISIS NILAI ===" << endl;
        cout << "1. Hitung Rata-rata Nilai Akhir Kelas" << endl;
        cout << "2. Cari Mahasiswa Berdasarkan NIM" << endl;
        cout << "3. Cari Mahasiswa Nilai Terendah" << endl;
        cout << "4. Keluar" << endl;
        cout << "Pilih opsi (1-4): ";
        cin >> pilihan;

        if (pilihan == 1) {
            if (jumlahMhs > 0) {
                cout << "\nRata-rata Nilai Akhir Kelas: " 
                     << fixed << setprecision(2) << (totalNilaiAkhir / jumlahMhs) << endl;
            } else {
                cout << "Data kosong.\n";
            }
        } 
        else if (pilihan == 2) {
            string cariNIM;
            cout << "Masukkan NIM yang dicari: ";
            cin >> cariNIM;
            cariMahasiswaNIM(mhs, jumlahMhs, cariNIM);
        } 
        else if (pilihan == 3) {
            cariNilaiTerendah(mhs, jumlahMhs);
        }
    } while (pilihan != 4);

    cout << "\nProgram Selesai." << endl;
    return 0;
}