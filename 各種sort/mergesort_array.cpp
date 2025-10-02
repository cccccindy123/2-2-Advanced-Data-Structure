#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <chrono>

using namespace std;

// merge function
void merge(int* array, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int* leftArray = new int[n1];
    int* rightArray = new int[n2];

    for (int i = 0; i < n1; ++i) {
        leftArray[i] = array[left + i];
    }
    for (int i = 0; i < n2; ++i) {
        rightArray[i] = array[mid + 1 + i];
    }

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (leftArray[i] <= rightArray[j]) {
            array[k] = leftArray[i];
            i++;
        } else {
            array[k] = rightArray[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        array[k] = leftArray[i];
        i++;
        k++;
    }

    while (j < n2) {
        array[k] = rightArray[j];
        j++;
        k++;
    }

    delete[] leftArray;
    delete[] rightArray;
}

// Merge Sort function
void mergeSort(int* array, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(array, left, mid);
        mergeSort(array, mid + 1, right);
        merge(array, left, mid, right);
    }
}

void measureSortingTime(int size) {
    int* data = new int[size];
    
    srand(time(0));
    for (int i = 0; i < size; ++i) {
        data[i] = rand() % 1000000; // 生成範圍在0到999999之間的隨機數
    }
    auto start = chrono::high_resolution_clock::now();
    mergeSort(data, 0, size - 1);
    auto end = chrono::high_resolution_clock::now();

    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start).count();
    cout << "排序 " << size << " 筆資料花費時間: " << duration << " 毫秒" << endl;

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