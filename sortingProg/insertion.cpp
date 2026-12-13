// insertion sorting algorithm
// 10 dec 2026
#include <iostream>
using namespace std;

void tampil(int data[], int n){
    for (int i = 0; i < n; i++){
        cout << data[i] << ' ';
    }
    cout << endl;
}

void insertionSort(int data[], int n){
    for (int i = 1; i < n; i++){
        int key = data[i];                      // elemen yang akan disisipkan
        int j = i - 1;
        while (j >= 0 && data[j] > key){        // geser elemen yang lebih besar dari key
            data[j + 1] = data[j];
            j--;
        }
        data[j + 1] = key;                      // sisipkan key pada posisi yang tepat
        cout << "Pass " << i << "   : ";
        tampil(data, n);
    }
}

int main(){
    int data[] = {64, 25, 12, 22, 11};
    int n = sizeof(data) / sizeof(data[0]);

    cout << "=== Insertion Sort ===" << endl;
    cout << "Data awal: ";
    tampil(data, n);

    insertionSort(data, n);

    cout << "Data akhir: ";
    tampil(data, n);

    return 0;
}