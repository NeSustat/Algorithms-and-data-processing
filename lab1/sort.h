#pragma once
#include <chrono>

struct SortResult {
    int* data;
    int size;
    long long time_ms;
    int iterations;
};

// Сортировка выбором
SortResult selectionSort(int arr[], int n);

// Быстрая сортировка
SortResult quickSort(int arr[], int n);
void quickSortRecursive(int arr[], int low, int high, int& iterations);

// Сортировка пузырьком (дополнительный алгоритм)
SortResult bubbleSort(int arr[], int n);

// Вспомогательные функции
void generateRandomArray(int arr[], int n);
int readFromFile(const char* filename, int arr[], int maxSize);
int removeDuplicates(int arr[], int n);
void printArray(int arr[], int n, int limit = 50);
void copyArray(int source[], int dest[], int n);
void writeResultsToCSV(const char* filename, const char* testType, int size, 
                       long long selectionTime, int selectionIter,
                       long long quickTime, int quickIter,
                       long long bubbleTime, int bubbleIter);