
//ini sebenarnya project semester 1 saya kak, tapi saya ubah dikit buat tugasnya hehe. gpp kan mas 

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct perdata {
    string id, Nama_penduduk, Umur, Agama, alamat, gol_darah, status;
    string batas = "====================";
};


//Login dan registrasi akun

struct user {
    string username, password;
};

bool is_id_exist(const string& id) {
    ifstream inputFile("dataPenduduk.txt");
    perdata Penduduk;

    while (getline(inputFile, Penduduk.id)) {
        if (Penduduk.id == id) {
            inputFile.close();
            return true; // ID sudah ada
        }

        // Baca baris-baris lainnya
        getline(inputFile, Penduduk.Nama_penduduk);
        getline(inputFile, Penduduk.Umur);
        getline(inputFile, Penduduk.Agama);
        getline(inputFile, Penduduk.alamat);
        getline(inputFile, Penduduk.gol_darah);
        getline(inputFile, Penduduk.status);
        getline(inputFile, Penduduk.batas);
    }

    inputFile.close();
    return false; // ID tidak ada
}

bool is_user_exist(const string& username, const string& password) {
    ifstream userFile("DataLogin.txt");
    user u;

    while (userFile >> u.username >> u.password) {
        if (u.username == username && u.password == password) {
            userFile.close();
            return true; // User ada
        }
    }

    userFile.close();
    return false; // User tidak ada
}

void register_user() {
    ofstream userFile("DataLogin.txt", ios::app);
    user u;

    cout << "Masukkan username: ";
    cin >> u.username;
    cout << "Masukkan password: ";
    cin >> u.password;

    userFile << u.username << " " << u.password << endl;

    userFile.close();

    cout << "Pendaftaran berhasil!" << endl;
}

bool login() {
    do {
    string username, password;

    cout << "Masukkan username: ";
    cin >> username;
    cout << "Masukkan password: ";
    cin >> password;

    if (is_user_exist(username, password)) {
        cout << "Login berhasil!" << endl;
        return true;
    } else {
        cout << "Login gagal. Anda belum Register atau Username atau password salah." << endl;
        cin.clear();
        cin.ignore();
        cin.get();
        return false;
    }
    }while (true);
}

void create_contact() {
    fstream myData;
    perdata Penduduk;

    cout << "Masukkan ID Penduduk Anda : ";
    cin >> Penduduk.id;
    cin.ignore();

    // Periksa apakah ID sudah ada
    if (is_id_exist(Penduduk.id)) {
        cout << "Penduduk dengan ID " << Penduduk.id << " sudah ada. Gunakan ID yang berbeda." << endl;
        return;
    }

    cout << "Masukkan Nama Anda : ";
    getline(cin, Penduduk.Nama_penduduk);
    cout << "Masukkan Umur Anda : ";
    getline(cin, Penduduk.Umur);
    cout << "Masukkan Nomor Agama : ";
    getline(cin, Penduduk.Agama);
    cout << "Masukkan Alamat: ";
    getline(cin, Penduduk.alamat);
    cout << "Masukkan gol_darah Anda : ";
    getline(cin, Penduduk.gol_darah);
    cout << "Masukkan Status nikah Anda : ";
    getline(cin, Penduduk.status);

    myData.open("dataPenduduk.txt", ios::app);

    myData << Penduduk.id << endl;
    myData << Penduduk.Nama_penduduk << endl;
    myData << Penduduk.Umur << endl;
    myData << Penduduk.Agama << endl;
    myData << Penduduk.alamat << endl;
     myData << Penduduk.gol_darah << endl;
      myData << Penduduk.status << endl;
    myData << Penduduk.batas << endl;

    myData.close();

    cout << "Penduduk dengan ID " << Penduduk.id << " berhasil ditambahkan." << endl;
}

void display(){
    fstream myData;
    perdata Penduduk;

    myData.open("dataPenduduk.txt");

    while (getline(myData, Penduduk.id))
    {
    getline(myData,Penduduk.Nama_penduduk);
    getline(myData,Penduduk.Umur);
    getline(myData,Penduduk.Agama);
    getline(myData,Penduduk.alamat);
    getline(myData,Penduduk.gol_darah);
    getline(myData,Penduduk.status);
    getline(myData,Penduduk.batas);
    
    cout << "ID: " << Penduduk.id << endl;
        cout << "Nama Awal: " << Penduduk.Nama_penduduk << endl;
        cout << "Nama Akhir: " << Penduduk.Umur << endl;
        cout << "No Agama: " << Penduduk.Agama << endl;
        cout << "Alamat: " << Penduduk.alamat << endl;
        cout << "Alamat: " << Penduduk.gol_darah << endl;
        cout << "Alamat: " << Penduduk.status << endl;
        cout << Penduduk.batas << endl;
        cout << "====================" << endl;
        
    }

    myData.close();
}

void delete_contact(string idToDelete) {
    ifstream inputFile("dataPenduduk.txt");
    ofstream outputFile("temp.txt");

    perdata Penduduk;

    while (getline(inputFile, Penduduk.id)) {
        getline(inputFile, Penduduk.Nama_penduduk);
        getline(inputFile, Penduduk.Umur);
        getline(inputFile, Penduduk.Agama);
        getline(inputFile, Penduduk.alamat);
        getline(inputFile, Penduduk.gol_darah);
        getline(inputFile, Penduduk.status);
        getline(inputFile, Penduduk.batas);

        if (Penduduk.id != idToDelete) {
            // Tulis ke file sementara jika ID tidak sesuai
            outputFile << Penduduk.id << endl;
            outputFile << Penduduk.Nama_penduduk << endl;
            outputFile << Penduduk.Umur << endl;
            outputFile << Penduduk.Agama << endl;
            outputFile << Penduduk.alamat << endl;
            outputFile << Penduduk.gol_darah << endl;
            outputFile << Penduduk.status << endl;
            outputFile << Penduduk.batas << endl;
        }
    }

    inputFile.close();
    outputFile.close();

    // Hapus file lama dan ganti dengan yang baru
    remove("dataPenduduk.txt");
    rename("temp.txt", "dataPenduduk.txt");
}

void edit_contact(string idToEdit) {
    ifstream inputFile("dataPenduduk.txt");
    ofstream outputFile("temp.txt");

    perdata Penduduk;

    while (getline(inputFile, Penduduk.id)) {
        getline(inputFile, Penduduk.Nama_penduduk);
        getline(inputFile, Penduduk.Umur);
        getline(inputFile, Penduduk.Agama);
        getline(inputFile, Penduduk.alamat);
        getline(inputFile, Penduduk.gol_darah);
        getline(inputFile, Penduduk.status);
        getline(inputFile, Penduduk.batas);

        if (Penduduk.id == idToEdit) {
            cout << "Masukkan Nama Anda: ";
            cin >> Penduduk.Nama_penduduk;
            cin.ignore();
            cout << "Masukkan Umur Anda: ";
            getline(cin, Penduduk.Umur);
            cout << "Masukkan No Agama Baru: ";
            getline(cin, Penduduk.Agama);
            cout << "Masukkan Alamat Baru: ";
            getline(cin, Penduduk.alamat);
            cout << "Masukkan Gol darah Anda: ";
            getline(cin, Penduduk.gol_darah);
            cout << "Masukkan Status Anda: ";
            getline(cin, Penduduk.status);
            
        }

        outputFile << Penduduk.id << endl;
        outputFile << Penduduk.Nama_penduduk << endl;
        outputFile << Penduduk.Umur << endl;
        outputFile << Penduduk.Agama << endl;
        outputFile << Penduduk.alamat << endl;
        outputFile << Penduduk.gol_darah << endl;
        outputFile << Penduduk.status << endl;
        outputFile << Penduduk.batas << endl;
    }

    inputFile.close();
    outputFile.close();

    // Hapus file lama dan ganti dengan yang baru
    remove("dataPenduduk.txt");
    rename("temp.txt", "dataPenduduk.txt");
}

int pilihan;

int main() {
    bool loggedIn = false;

    while (1) {
        system("cls");
        if (!loggedIn) {
            cout << "=== MENU ADMIN  ===" << endl;
            cout << "1. Login Akun" << endl;
            cout << "2. Register Akun" << endl;
            cout << "3. Keluar Program" << endl;

            cout << "Pilih menu: ";
            cin >> pilihan;

            switch (pilihan) {
                case 1:
                    system("cls");
                    loggedIn = login();
                    break;
                case 2:
                    system("cls");
                    register_user();
                    break;
                case 3:
                    system("cls");
                    cout << "Anda Keluar dari Program." << endl;
                    return 0;
                default:
                    cout << "Masukan Angka yang Terdapat Pada Menu Admin !" << endl;
                    break;
            }
        } else {
            system("cls");
            
            cout << "==============================================" << endl;
            cout << "========= ADMIN PROGRAM DATA PENDUDUK ========" << endl;
            cout << "==============================================" << endl;
            cout << "[1]. Input Penduduk" << endl;
            cout << "[2]. Lihat Penduduk" << endl;
            cout << "[3]. Hapus Penduduk" << endl;
            cout << "[4]. Edit Penduduk" << endl;
            cout << "[5]. Keluar" << endl;

        cout << "Pilih menu : "; cin >> pilihan;

        switch (pilihan){
        case 1: {
            
            system("cls");
                int menu;
                do {
                    create_contact();
                    cout << "Apakah ingin menginput Penduduk lagi ? [0] Ya || [1] Tidak : ";
                    while (!(cin >> menu) || (menu != 0 && menu != 1)) {
                        cout << "Masukkan pilihan yang valid (0 atau 1): ";
                        cin.clear();
                        // Membersihkan input buffer sampai menemukan karakter newline
                        while (cin.get() != '\n');
                    }
                } while (menu == 0);
                break;
        
        case 2: {
            
            system("cls");
                int menu;
                do {
                    display();
                    cout << "Apakah ingin melihat Penduduk lagi ? [0] Ya || [1] Tidak : ";
                    while (!(cin >> menu) || (menu != 0 && menu != 1)) {
                        cout << "Masukkan pilihan yang valid (0 atau 1): ";
                        cin.clear();
                        // Membersihkan input buffer sampai menemukan karakter newline
                        while (cin.get() != '\n');
                    }
                } while (menu == 0);
                break;
        }

        case 3: {
            
            string yakin;
           
                
                string idToDelete;
                cout << "Masukkan ID Penduduk yang ingin dihapus: ";
                cin >> idToDelete;
                cout << "Apakah anda yakin ingin menghapus Penduduk tersebut? [y/n] : "; cin >> yakin;
                if (yakin == "y")
                {
                    delete_contact(idToDelete);
                    cout << "Penduduk dengan ID " << idToDelete << " telah dihapus." << endl;
                } else {
                    menu == 0;
                }
                
                
            
            break;
             

        }

        case 4: {
            
            system("cls");
            string idToEdit;
                cout << "Masukkan ID Penduduk yang ingin diedit: ";
                cin >> idToEdit;
                edit_contact(idToEdit);
                cout << "Penduduk dengan ID " << idToEdit << " telah diedit." << endl;
                break;
        }

        case 5: {
            
            system("cls");
            cout << "Good morning, and in case i dont see ya, good afternoon, good evening, and good night!" << endl;
            return 0;
        }
        
        default:
            cout << "Pilihan tidak valid. Silakan pilih lagi." << endl;
            break;
            }
        }
    }
}