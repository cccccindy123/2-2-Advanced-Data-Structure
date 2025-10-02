#include <iostream>
#include <vector>
#include <ctime>
#include <chrono>
#include <cstdlib>

using namespace std;

// Shell Sort function
// 使用的間隔大小為 size/2 -> size/4 -> ... -> 1
void shellSort(int arr[], int n) {
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j;
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap) {
                arr[j] = arr[j - gap];
            }
            arr[j] = temp;
        }
    }
}

void measureSortingTime(int size) {
    int* data = new int[size];

    // 隨機生成數據
    srand(time(0));
    for (int i = 0; i < size; ++i) {
        data[i] = rand() % 1000000;
    }
    auto start = chrono::high_resolution_clock::now();
    shellSort(data, size);
    auto end = chrono::high_resolution_clock::now();

    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start).count();
    cout << "排序 " << size << " 筆資料所需時間: " << duration << " 毫秒" << endl;
    
    delete[] data;
}

int main() {
    int sizes[12] = {10000, 50000, 100000, 200000, 300000, 400000,
                     500000, 600000, 700000, 800000, 900000, 1000000};
    
    for (int i = 0; i < 12; i++) {
        measureSortingTime(sizes[i]);     
    }
    
    return 0;
}