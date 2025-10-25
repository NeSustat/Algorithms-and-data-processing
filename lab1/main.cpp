#include <iostream>
#include <fstream>
#include "sort.h"

const int MAX_SIZE = 50000;

void createCSVHeader(const char* filename) {
    std::ofstream file(filename);
    if (file.is_open()) {
        file << "Test,Size,Selection Time (us),Selection Iterations,Quick Time (us),Quick Iterations,Bubble Time (us),Bubble Iterations\n";
        file.close();
    }
}

void testRandomArrays() {
    std::cout << "Testing random arrays...\n";
    int sizes[] = {100, 500, 1000, 2000, 5000};
    
    for (int i = 0; i < 5; i++) {
        int n = sizes[i];
        std::cout << "Size " << n << ": ";
        
        for (int test = 1; test <= 3; test++) {
            int* arr = new int[n];
            generateRandomArray(arr, n);
            
            SortResult result1 = selectionSort(arr, n);
            SortResult result2 = quickSort(arr, n);
            SortResult result3 = bubbleSort(arr, n);
            
            char testName[50];
            sprintf(testName, "Random %d elements (test %d)", n, test);
            
            writeResultsToCSV("results.csv", testName, n,
                            result1.time_ms, result1.iterations,
                            result2.time_ms, result2.iterations,
                            result3.time_ms, result3.iterations);
            
            std::cout << "Test" << test << " ";
            
            delete[] result1.data;
            delete[] result2.data;
            delete[] result3.data;
            delete[] arr;
        }
        std::cout << "done\n";
    }
}

void testFileData() {
    std::cout << "Testing file data...\n";
    
    int* arr = new int[MAX_SIZE];
    int n = readFromFile("moscow_2021.txt", arr, MAX_SIZE);
    
    if (n == 0) {
        std::cout << "File error\n";
        delete[] arr;
        return;
    }
    
    std::cout << "Elements: " << n << "\n";
    
    SortResult result1 = selectionSort(arr, n);
    std::cout << "Selection: " << result1.time_ms << "us ";
    
    SortResult result2 = quickSort(arr, n);
    std::cout << "Quick: " << result2.time_ms << "us ";
    
    SortResult result3 = bubbleSort(arr, n);
    std::cout << "Bubble: " << result3.time_ms << "us\n";
    
    writeResultsToCSV("results.csv", "Moscow 2021 file data", n,
                    result1.time_ms, result1.iterations,
                    result2.time_ms, result2.iterations,
                    result3.time_ms, result3.iterations);
    
    // Show unique values
    int uniqueCount = removeDuplicates(result1.data, result1.size);
    std::cout << "Unique: " << uniqueCount << "\n";
    printArray(result1.data, uniqueCount);
    
    delete[] result1.data;
    delete[] result2.data;
    delete[] result3.data;
    delete[] arr;
}

int main() {
    int choice;
    std::cout << "1 - single test, 2 - full testing: ";
    std::cin >> choice;
    
    if (choice == 1) {
        // Single test mode
        int n;
        std::cout << "n = ";
        std::cin >> n;
        
        int* arr = new int[n];
        generateRandomArray(arr, n);
        
        std::cout << "Original: ";
        printArray(arr, n);
        
        std::cout << "\nSelection Sort:\n";
        SortResult result1 = selectionSort(arr, n);
        printArray(result1.data, result1.size);
        std::cout << "Time: " << result1.time_ms << " us\n";
        delete[] result1.data;
        
        std::cout << "\nQuick Sort:\n";
        SortResult result2 = quickSort(arr, n);
        printArray(result2.data, result2.size);
        std::cout << "Time: " << result2.time_ms << " us\n";
        delete[] result2.data;
        
        std::cout << "\nBubble Sort:\n";
        SortResult result3 = bubbleSort(arr, n);
        printArray(result3.data, result3.size);
        std::cout << "Time: " << result3.time_ms << " us\n";
        delete[] result3.data;
        
        delete[] arr;
    }
    else if (choice == 2) {
        // Full testing mode
        createCSVHeader("results.csv");
        testRandomArrays();
        testFileData();
        std::cout << "Results saved to results.csv\n";
    }
    
    return 0;
}