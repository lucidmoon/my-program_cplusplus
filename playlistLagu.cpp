// Case Studi - Implementasi Linkedlist Circular - Prak. Struktur Data
// Lab Besar TI - 3 Dec 2026
#include <iostream>
#include <string>
using namespace std;

struct Song {
    string title;
    string artist;
    Song* next;
};

class Playlist {
private:
    Song* head;
    Song* tail;
    Song* currentSong;

public:
    Playlist() {
        head = nullptr;
        tail = nullptr;
        currentSong = nullptr;
    }

    // Menambahkan lagu ke akhir playlist
    void addSong(string title, string artist) {
        Song* newSong = new Song();
        newSong->title = title;
        newSong->artist = artist;

        if (head == nullptr) {
            head = newSong;
            tail = newSong;
            newSong->next = head;
            currentSong = head;
        } else {
            tail->next = newSong;
            tail = newSong;
            tail->next = head;
        }
        cout << "[+] Lagu ditambahkan: \"" << title << "\" - " << artist << endl;
    }

    // Memutar lagu yang sedang aktif
    void playCurrent() {
        if (currentSong == nullptr) {
            cout << "Playlist masih kosong!" << endl;
            return;
        }
        cout << ">> Sedang memutar: \"" << currentSong->title 
             << "\" oleh " << currentSong->artist << endl;
    }

    // Pindah ke lagu berikutnya (otomatis loop jika di lagu terakhir)
    void nextSong() {
        if (currentSong == nullptr) {
            cout << "Playlist masih kosong!" << endl;
            return;
        }
        currentSong = currentSong->next;
        playCurrent();
    }

    // Menghapus lagu berdasarkan judul
    void removeSong(string title) {
        if (head == nullptr) {
            cout << "Playlist kosong." << endl;
            return;
        }

        Song* curr = head;
        Song* prev = tail;

        do {
            if (curr->title == title) {
                // kalo cuman ada 1 lagu di playlist
                if (curr == head && curr == tail) {
                    head = nullptr;
                    tail = nullptr;
                    currentSong = nullptr;
                } else {
                    // kalau current song dihapus, geser ke lagu setelahnya
                    if (currentSong == curr) {
                        currentSong = curr->next;
                    }

                    if (curr == head) {
                        head = head->next;
                        tail->next = head;
                    } else if (curr == tail) {
                        tail = prev;
                        tail->next = head;
                    } else {
                        prev->next = curr->next;
                    }
                }
                delete curr;
                cout << "[-] Lagu \"" << title << "\" berhasil dihapus." << endl;
                return;
            }
            prev = curr;
            curr = curr->next;
        } while (curr != head);

        cout << "[!] Lagu \"" << title << "\" tidak ditemukan." << endl;
    }

    // display semua daftar lagu
    void showPlaylist() {
        if (head == nullptr) {
            cout << "Playlist kosong." << endl;
            return;
        }

        Song* temp = head;
        int nomor = 1;
        cout << "\n\n=== DAFTAR PLAYLIST ===" << endl;
        do {
            cout << nomor++ << ". " << temp->title << " - " << temp->artist;
            if (temp == currentSong) {
                cout << "  <-- (Diputar)";
            }
            cout << endl;
            temp = temp->next;
        } while (temp != head);
        cout << "=======================\n" << endl;
    }

    ~Playlist() {
        if (head == nullptr) return;
        Song* curr = head->next;
        while (curr != head) {
            Song* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        delete head;
    }
};

int main() {
    Playlist myPlaylist;

    // Menambah lagu
    myPlaylist.addSong("There Was A Time", "GnR");
    myPlaylist.addSong("No Speak", "At Vance");
    myPlaylist.addSong("Soothsayer", "Buckethead");

    cout << endl;

    int pilihan;
    string judulLagu, penyanyi;
    do
    {
        cout << "===== PROGRAM PLAYLIST LAGU =====\n";
        cout << "1. Show Playlist\n";
        cout << "2. Tambah Lagu\n";
        cout << "3. Hapus Lagu\n";
        cout << "4. Play Current lagu\n";
        cout << "5. Play Next lagu\n";
        cout << "0. Keluar\n\n";

        cout << "Pilih menu: ";
        cin >> pilihan;

        // Cegah infinite loop jika user input selain angka
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            pilihan = -1; // Arahkan ke default
        } else {
            // Bersihkan karakter '\n' di buffer sebelum memakai getline
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (pilihan) {
            case 1: myPlaylist.showPlaylist();
                    break;
            case 2: cout << "Masukkan judul lagu: ";
                    getline(cin, judulLagu);
                    cout << "Masukkan nama penyanyi: ";
                    getline(cin, penyanyi);
                    myPlaylist.addSong(judulLagu, penyanyi);
                    break;
            case 3: cout << "Masukkan judul lagu yang mau dihapus: ";
                    getline(cin, judulLagu);
                    myPlaylist.removeSong(judulLagu);
                    break;
            case 4: myPlaylist.playCurrent();
                    break;
            case 5: myPlaylist.nextSong();
                    break;
            case 0: cout << "Program Selesai.\n";
                    break;
            default: 
                    cout << "Pilihan tidak tersedia!\n";
                    break;
        }
        cout << endl;

    } while (pilihan != 0);

    return 0;
}
