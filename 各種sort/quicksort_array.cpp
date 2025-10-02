#include <iostream>
#include <vector>
#include <ctime>
#include <chrono>

using namespace std;

// Quick Sort function
void quickSort(int arr[], int left, int right) {
    int i = left, j = right;
    int pivot = arr[(left + right) / 2];    // 中間當pivot
    
    while (i <= j) {
        while (arr[i] < pivot) i++; // 直到找到比pivot大的值
        while (arr[j] > pivot) j--; // 直到找到比pivot小的值
        if (i <= j) {
            swap(arr[i], arr[j]);   // 交換位置，使pivot左邊的值都比pivot小，右邊都比pivot大
            i++;
            j--;
        }
    }
    
    if (left < j) quickSort(arr, left, j);
    if (i < right) quickSort(arr, i, right);
}

void measureSortingTime(int size) {
    int* data = new int[size];
    
    // 隨機生成數據
    srand(time(0));
    for (int i = 0; i < size; ++i) {
        data[i] = rand() % 1000000;
    }
    
    auto start = chrono::high_resolution_clock::now();
    quickSort(data, 0, size - 1);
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