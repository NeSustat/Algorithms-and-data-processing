#include "sort.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

// Сортировка выбором
SortResult selectionSort(int arr[], int n) {
    int* sortedArr = new int[n];
    copyArray(arr, sortedArr, n);
    
    auto start = std::chrono::high_resolution_clock::now();
    int iterations = 0;
    
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            iterations++;
            if (sortedArr[j] < sortedArr[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            std::swap(sortedArr[i], sortedArr[minIndex]);
        }
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    long long time_ms = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    
    return {sortedArr, n, time_ms, iterations};
}

// Быстрая сортировка
SortResult quickSort(int arr[], int n) {
    int* sortedArr = new int[n];
    copyArray(arr, sortedArr, n);
    
    auto start = std::chrono::high_resolution_clock::now();
    int iterations = 0;
    
    quickSortRecursive(sortedArr, 0, n - 1, iterations);
    
    auto end = std::chrono::high_resolution_clock::now();
    long long time_ms = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    
    return {sortedArr, n, time_ms, iterations};
}

void quickSortRecursive(int arr[], int low, int high, int& iterations) {
    if (low < high) {
        int pivot = arr[high];
        int i = low - 1;
        
        for (int j = low; j < high; j++) {
            iterations++;
            if (arr[j] < pivot) {
                i++;
                std::swap(arr[i], arr[j]);
            }
        }
        std::swap(arr[i + 1], arr[high]);
        int pi = i + 1;
        
        quickSortRecursive(arr, low, pi - 1, iterations);
        quickSortRecursive(arr, pi + 1, high, iterations);
    }
}

// Сортировка пузырьком
SortResult bubbleSort(int arr[], int n) {
    int* sortedArr = new int[n];
    copyArray(arr, sortedArr, n);
    
    auto start = std::chrono::high_resolution_clock::now();
    int iterations = 0;
    
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            iterations++;
            if (sortedArr[j] > sortedArr[j + 1]) {
                std::swap(sortedArr[j], sortedArr[j + 1]);
            }
        }
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    long long time_ms = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    
    return {sortedArr, n, time_ms, iterations};
}

// Вспомогательные функции
void generateRandomArray(int arr[], int n) {
    srand(time(nullptr));
    int range = n / 2 + 5; // Диапазон примерно в 2 раза меньше размера массива
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % range;
    }
}

int readFromFile(const char* filename, int arr[], int maxSize) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "error: " << filename << std::endl;
        return 0;
    }
    
    int count = 0;
    int value;
    while (file >> value && count < maxSize) {
        arr[count] = value;
        count++;
    }
    
    file.close();
    return count;
}

int removeDuplicates(int arr[], int n) {
    if (n <= 1) return n;
    
    int j = 0;
    for (int i = 0; i < n - 1; i++) {
        if (arr[i] != arr[i + 1]) {
            arr[j++] = arr[i];
        }
    }
    arr[j++] = arr[n - 1];
    
    return j;
}

void printArray(int arr[], int n, int limit) {
    int printCount = (n > limit) ? limit : n;
    for (int i = 0; i < printCount; i++) {
        std::cout << arr[i] << " ";
    }
    if (n > limit) {
        std::cout << "... (" << limit << "/" << n << ")";
    }
    std::cout << std::endl;
}

void copyArray(int source[], int dest[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = source[i];
    }
}

void writeResultsToCSV(const char* filename, const char* testType, int size,
                       long long selectionTime, int selectionIter,
                       long long quickTime, int quickIter,
                       long long bubbleTime, int bubbleIter) {
    std::ofstream file(filename, std::ios::app);
    if (file.is_open()) {
        file << testType << "," << size << ","
             << selectionTime << "," << selectionIter << ","
             << quickTime << "," << quickIter << ","
             << bubbleTime << "," << bubbleIter << "\n";
        file.close();
    }
}