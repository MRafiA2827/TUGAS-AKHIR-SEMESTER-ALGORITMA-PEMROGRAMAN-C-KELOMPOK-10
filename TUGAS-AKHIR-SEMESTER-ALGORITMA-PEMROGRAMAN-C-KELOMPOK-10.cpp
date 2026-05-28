#include <iostream>
#include <string>
#include <fstream>
using namespace std;

struct Mahasiswa
{
    string nama;
    string kelas;
    string nim;
};

void inputData(Mahasiswa mhs[], int &jumlah);


int main () {
Mahasiswa mhs[100];
int jumlah_data = 0;
int pilihan;

bacaFile(mhs, jumlah_data);

//buat menu utamanyaa
    do
    {
        cout << "\n== Sistem Data Mahasiswa ===" << endl;
        cout << "1. Input Data Mahasiswa" << endl;
        cout << "2. Cari NIM" << endl;
        cout << "3. Urutkan Data" << endl;
        cout << "4. Simpen ke File" << endl;
        cout << "5. Tampilkan Semua Data" << endl;
        cout << "6. Keluar" << endl;
        cin >> pilihan;

        switch (pilihan)
        {
        case 1: 
        inputData(mhs, jumlah_data); 
            break;

        case 2: 
        cariNIM(mhs, jumlah_data); 
            break;
        
        case 3: 
        sortingData(mhs, jumlah_data); 
            break;

        case 4: 
        simpanFile(mhs, jumlah_data); 
            break;
            
        case 5: 
        tampilkanData(mhs, jumlah_data); 
            break;

        case 6: 
        cout << "=== Terima kasih ===" << endl;
            break;

        default:
        cout << "=== Pilihan Tidak Valid ===" << endl;
            break;
        }

    } while (pilihan != 6);

    return 0;
}

// 1. input data
void inputData(Mahasiswa mhs[], int &jumlah){
    cout << "\n-- Input Data Mahasiswa --" << endl;
    cout << "Masukkan Nama:" << endl;
    cin >> mhs[jumlah].nama;
    cin.ignore();

    cout << "Masukkan Kelas:" << endl;
    cin >> mhs[jumlah].kelas;
    getline(cin, mhs[jumlah].kelas);

    cout << "Masukkan Kelas:" << endl;
    cin >> mhs[jumlah].nim;
    getline(cin, mhs[jumlah].nim);

    jumlah++;
    cout << "-- Data Berhasil Ditambahkan --" << endl;
}

void tampilkanData(Mahasiswa mhs[], int jumlah) {
    cout << "\n-- Daftar Mahasiswa --" << endl;
    if (jumlah == 0) {
       cout <<"-- Belum Ada Data --" << endl;
       return;
    }
    for (int i = 0; i < jumlah; i++)
    {
        cout << i + 1 << ". Nama: " << mhs[i].nama << " | Kelas: " << mhs[i].kelas << " | NIM: " << mhs[i].nim << endl;
    }
}

//2. cari nim
void cariNIM(Mahasiswa mhs[], int jumlah){
//tinggal lengkapin disini (pp)
}

//3. sorting
void sortingData(Mahasiswa mhs[], int jumlah){
//tinggal lengkapin disini (rara)
}


//4. file handling
void simpanFile(Mahasiswa mhs[], int jumlah){
//tinggal lengkapin disini (pp)
}

void bacaFile(Mahasiswa mhs[], int jumlah){
//tinggal lengkapin disini (rara)
}