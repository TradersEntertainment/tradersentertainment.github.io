#include "functions.hpp"

int sumArray(const int arr[], int n) {
    if (n <= 0) return 0;
    int sum = 0;
    for (int i = 0; i < n; ++i) {
        sum += arr[i];
    }
    return sum;
}

int findMax(const int arr[], int n) {
    if (n <= 0) return 0; 
    int maxVal = arr[0];
    for (int i = 1; i < n; ++i) {
        if (arr[i] > maxVal) {
            maxVal = arr[i];
        }
    }
    return maxVal;
}

void reverseArray(int arr[], int n) {
    int left = 0;          
    int right = n - 1;     

    while (left < right) {
        
       int temp = arr[right];    
       arr[right] = arr[left];   
       arr[left] = temp;         
        left++;
        right--;
    }
}

bool isSorted(const int arr[], int n) {
    for (int i = 1; i < n ; ++i){
        if (arr[i] < arr[i - 1]) {
            return false;
        }
    }
    return true;
}

int countGreaterThanAverage(const int arr[], int n) {
    int sum = sumArray(arr, n);
    int count = 0;
    
    for (int i = 0; i < n; ++i) {
        if (arr[i] * n > sum) {
            count++;
        }
    }
    return count;
}
