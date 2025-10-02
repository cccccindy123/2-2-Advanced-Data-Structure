#include <iostream>
#include <vector>
#include <ctime>
#include <chrono>

using namespace std;

// QuickSort function
void quickSort(vector<int>& arr, int left, int right) {
    int i = left, j = right;
    int pivot = arr[(left + right) / 2];    // 中間當pivot
    
    while (i <= j) {
        while (arr[i] < pivot) i++;     // 直到找到比pivot大的值
        while (arr[j] > pivot) j--;     // 直到找到比pivot小的值
        if (i <= j) {
            swap(arr[i], arr[j]);   // 交換位置，使pivot左邊的值都比pivot小，右邊都比pivot大
            i++;
            j--;
        }
    }
    
    if (left < j) quickSort(arr, left, j);
    if (i < right) quickSort(arr, i, right);
}

vector<int> generateRandomData(int size) {
    vector<int> data(size);
    for (int i = 0; i < size; i++) {
        data[i] = rand() % 1000000; // 隨機生成 0 到 999999 之間的數字
    }
    return data;
}

int main() {
    int sizes[12] = {10000, 50000, 100000, 200000, 300000, 400000, 500000, 600000, 700000, 800000, 900000, 1000000};
    
    for (int size : sizes) {
        vector<int> data = generateRandomData(size);
        
        auto start = chrono::high_resolution_clock::now();  // 紀錄排序開始時間
        quickSort(data, 0, size - 1);
        auto end = chrono::high_resolution_clock::now();    // 紀錄排序結束時間

        chrono::duration<double> elapsed = end - start;
        cout << "Sorting " << size << " elements took " << elapsed.count() << " seconds." << endl;
    }
    
    return 0;
}