#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <chrono>

using namespace std;
using namespace std::chrono;

// 用來進行 heapify 的函式
void heapify(vector<int>& arr, int n, int i) {
    int largest = i; // 將最大元素設為根節點
    int left = 2 * i + 1; // 左子節點
    int right = 2 * i + 2; // 右子節點

    // 如果左子節點比根節點大
    if (left < n && arr[left] > arr[largest])
        largest = left;

    // 如果右子節點比目前最大的元素大
    if (right < n && arr[right] > arr[largest])
        largest = right;

    // 如果最大元素不是根節點
    if (largest != i) {
        swap(arr[i], arr[largest]);

        // 進一步對受影響的子樹進行 heapify
        heapify(arr, n, largest);
    }
}

// Heap Sort 函式
void heapSort(vector<int>& arr) {
    int n = arr.size();

    // 建立 heap（重新排列陣列）
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    // 提取一個接一個的元素
    for (int i = n - 1; i > 0; i--) {
        // 移動當前根節點到結尾
        swap(arr[0], arr[i]);

        // 對減少大小的 heap 進行 heapify
        heapify(arr, i, 0);
    }
}

// 產生隨機資料的函式
vector<int> generateRandomData(int size) {
    vector<int> data(size);
    for (int i = 0; i < size; i++) {
        data[i] = rand() % 1000000; // 隨機生成 0 到 999999 之間的數字
    }
    return data;
}

int main() {
    vector<int> sizes = {10000, 50000, 100000, 200000, 300000, 400000, 500000, 600000, 700000, 800000, 900000, 1000000};
    
    srand(time(0)); // 使用目前時間作為隨機種子
    
    for (int size : sizes) {
        vector<int> data = generateRandomData(size);
        
        auto start = high_resolution_clock::now();
        heapSort(data);
        auto end = high_resolution_clock::now();
        
        auto duration = duration_cast<milliseconds>(end - start).count();
        
        cout << "排序 " << size << " 筆資料所需時間: " << duration << " 毫秒" << endl;
    }
    
    return 0;
}
