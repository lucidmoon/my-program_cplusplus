#include <iostream>
using namespace std;

// Membuat struktur node
struct Node {
    int data;
    Node* next;
};

// Membuat Head
Node* head = NULL;

// Insert di awal
void insertAwal(int nilai){
    Node* baru = new Node;

    baru->data = nilai;
    baru->next = head;

    head = baru;

    cout << "Data berhasil ditambahkan!\n";
}

// Insert di akhir
void insertAkhir(int nilai){
    Node* baru = new Node;

    baru->data = nilai;
    baru->next = NULL;

    if (head == NULL){
        head = baru;
    }
    else {
        Node* bantu = head;

        while (baru->next != NULL){
            bantu = bantu->next;
        }

        bantu->next = baru;
    }
    cout << "Data berhasil ditambahkan!\n";
}

// Insert setelah nilai tertentu
void insertSetelah(int target, int nilai){
    Node* bantu = head;

    while (bantu != NULL && bantu->data != target){
        bantu = bantu->next;
    }
    if (bantu == NULL){
        cout << "Data target tidak ditemukan!\n";
        return;
    }

    Node* baru = new Node;

    baru->data = nilai;
    baru->next = bantu->next;

    bantu->next = baru;

    cout << "Data berhasil ditambahkan!\n";
}

// Delete berdasarkan nilai
void hapusData(int nilai){
    Node* bantu = head;
    Node* sebelumnya = NULL;

    while (bantu != NULL && bantu->data != nilai){
        sebelumnya = bantu;
        bantu = bantu->next;
    }

    if (bantu == NULL){
        cout << "Data tidak ditemukan!\n";
        return;
    }

    if (sebelumnya == NULL){
        head = bantu->next;
    }
    else{
        sebelumnya->next = bantu->next;
    }
    delete bantu;

    cout << "Data berhasil dihapus!\n";
}

// Traverse / mengirimkan data
void tampilkan(){
    if (head == NULL){
        cout << "Linked List kosong!\n";
        return;
    }

    Node* bantu = head;

    cout << "Isi Linked List: ";

    while(bantu != NULL){
        cout << bantu->data << " -> ";
        bantu = bantu->next;
    }

    cout << "NULL\n";
}

int main() {
    int pilihan, nilai, target;

    do{
        cout << "\n===== SINGLE LINKED LIST =====\n";
        cout << "1. Insert Awal\n";
        cout << "2. Insert Akhir\n";
        cout << "3. Insert Setelah Data\n";
        cout << "4. Delete\n";
        cout << "5. Tampilkan\n";
        cout << "0. Keluar\n";

        cout << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan){
            case 1: cout << "Masukkan nilai: ";
                    cin >> nilai;
                    insertAwal(nilai);
                    break;
            case 2: cout << "Masukkan nilai: ";
                    cin >> nilai;
                    insertAkhir(nilai);
                    break;
            case 3: cout << "Masukkan data target: ";
                    cin >> target;

                    cout << "Masukkan nilai baru: ";
                    cin >> nilai;

                    insertSetelah(target, nilai);
                    break;
            case 4: cout << "Masukkan nilai yang dihapus: ";
                    cin >> nilai;
                    hapusData(nilai);
                    break;
            case 5: tampilkan();
                    break;
            case 0: cout << "Program Selesai!\n";
                    break;
            default: cout << "Pilihan tidak tersedia!\n";
        }

    }
    while ( pilihan != 0);

    //Membersihkan seluruh node
    while (head != NULL){
        Node* hapus = head;
        head = head->next;
        delete hapus;
    }

    return 0;
}
