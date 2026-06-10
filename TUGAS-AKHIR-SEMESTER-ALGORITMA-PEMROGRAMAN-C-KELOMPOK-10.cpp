#include <iostream>
#include <string> 
#include <fstream>

using namespace std;

const int MAX_BARANG = 100;
const string FILE_NAME = "gudang.txt";

struct Barang{
    string kode;
    string nama;
    int stok;
};

int bacaFile(Barang arr[]);
    void simpanFile(Barang arr[], int count);
    void tampilkanmenu();
    void barangmasuk();
    void barangkeluar();
    void cariBarang();
    void sortingbarang();
    void laporanstokminimum();
    void keluar();
    void clearScreen();


int main(){
    Barang arr[MAX_BARANG];
    bacaFile(arr); 

    int pilihan;
    do {
        tampilkanmenu();
        cin >> pilihan;
        cin.ignore(); 

        switch (pilihan)
        {
        case 1:
            barangmasuk();
            break;
        case 2:
            barangkeluar();
            break;
        case 3:
            cariBarang(); 
            break;
        case 4:
            sortingbarang();
            break;
        case 5:
            laporanstokminimum();
            break;
        case 6:
            keluar();
            break;
        default:
            cout << "Pilihan tidak valid!\n";
            break;
        }
        
    } while (pilihan != 6); 

    return 0;
}

int bacaFile(Barang arr[]){
    ifstream file(FILE_NAME);
    int count = 0;
    if (file.is_open()){
        while (file >> arr[count].kode >> arr[count].nama >> arr[count].stok){
            count++;
        }
        file.close();
    }
    return count;
}

void clearScreen(){
    #ifdef _WIN32
    system("cls");
    #else
    system("clear");
    #endif   
}

void tampilkanmenu(){
    cout << "\n=== SISTEM INVENTARIS BARANG GUDANG ===\n";
    cout << "1. Barang Masuk\n";
    cout << "2. Barang Keluar\n";
    cout << "3. Cari Barang\n";
    cout << "4. Sorting Stok Barang\n";
    cout << "5. Laporan Barang Stok Minimum\n";
    cout << "6. Keluar\n";
    cout << "Masukkan Pilihan: ";
}

void simpanFile(Barang arr[], int count){
    ofstream file("gudang.txt");
    if (file.is_open()){
        for (int i = 0; i < count; i++){
            file << arr[i].kode << " " << arr[i].nama << " " << arr[i].stok << "\n";
        }
        file.close();
    }
}

void cariBarang(){
    Barang arr[MAX_BARANG];
    int count = bacaFile(arr); 

    string cari;
    cout << "Masukkan nama barang yang ingin dicari: "; cin >> cari; 

    bool ada = false;
    for (int i = 0; i < count; i++) {
        if (arr[i].nama == cari) { 
            ada = true;
            cout << "Barang ditemukan! Kode: " << arr[i].kode << ", Nama: " << arr[i].nama << ", Stok: " << arr[i].stok << "\n";
            break;
        }
    }

    if (!ada) {
        cout << "Barang tidak ditemukan.\n"; 
    }
}

void barangmasuk(){
    Barang arr[MAX_BARANG];
    int count = bacaFile(arr); 

    string kode, nama;
    int jumlah;
    cout << "Masukkan Kode Barang: "; cin >> kode;
    cout << "Masukkan Nama Barang: "; cin >> nama;
    cout << "Masukkan Jumlah Masuk: "; cin >> jumlah;

    bool ditemukan = false;
    for (int i = 0; i < count; i++) {
        if (arr[i].kode == kode) {
            arr[i].stok += jumlah; 
            ditemukan = true;
            break;
        }
    }

    if (!ditemukan) {
        arr[count].kode = kode;
        arr[count].nama = nama;
        arr[count].stok = jumlah;
        count++;
    }

    simpanFile(arr, count);
    cout << "Menampilkan barang masuk: " << nama << " berhasil ditambahkan!\n";
}

void barangkeluar(){
    Barang arr[MAX_BARANG];
    int count = bacaFile(arr); 

    string kode, nama;
    int jumlah;
    cout << "Masukkan Nama Barang: "; cin >> nama;
    cout << "Masukkan Kode Barang: "; cin >> kode;
    cout << "Masukkan Jumlah Keluar: "; cin >> jumlah;

    bool ditemukan = false;
    for (int i = 0; i < count; i++) {
        if (arr[i].kode == kode && arr[i].nama == nama) {
            ditemukan = true;
            if (arr[i].stok >= jumlah) {
                arr[i].stok -= jumlah; 
                cout << "Menampilkan barang keluar: " << nama << " berhasil dikurangi.\n"; 
            } else {
                cout << "Stok tidak mencukupi!\n";
            }
            break;
        }
    }

    if (!ditemukan) {
        cout << "Barang tidak ditemukan.\n";
    }

    simpanFile(arr, count); 
}

void sortingbarang(){
    Barang arr[MAX_BARANG];
    int count = bacaFile(arr); 

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (arr[j].stok < arr[j+1].stok) { 
                Barang temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }

    char konfirmasi;
    cout << "Apakah Anda ingin menyimpan hasil sortir? (y/n): "; cin >> konfirmasi; 

    if (konfirmasi == 'y' || konfirmasi == 'Y') { 
        simpanFile(arr, count);
        cout << "Sortir berhasil!\n";
        cout << "Tampilkan hasil sorting:\n"; 
        for(int i = 0; i < count; i++) {
            cout << arr[i].kode << " - " << arr[i].nama << " - " << arr[i].stok << "\n";
        }
    } else { 
        cout << "Sortir dibatalkan.\n"; 
    }
}

void laporanstokminimum() {
    Barang arr[MAX_BARANG];
    int count = bacaFile(arr); 

    string nama;
    cout << "Masukkan nama barang: "; cin >> nama; 

    bool ditemukan = false;
    for (int i = 0; i < count; i++) {
        if (arr[i].nama == nama) {
            ditemukan = true;
            if (arr[i].stok < 10) { 
                cout << "Barang berhasil dan ditampilkan: " << arr[i].nama << " (Stok Minimum: " << arr[i].stok << ")\n"; 
            } else { 
                cout << "Barang dibatalkan. Stok masih aman (" << arr[i].stok << ").\n"; 
            }
            break;
        }
    }
    
    if (!ditemukan) {
        cout << "Barang tidak ditemukan.\n";
    }
}

void keluar() {
    cout << "Output: Terima kasih\n"; 
    cout << "Keluar dari menu\n"; 
}