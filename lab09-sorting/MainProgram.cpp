/************************************************************
 CMP2003 - Data Structures
 LAB 9 - Sorting
 ------------------------------------------------------------
 THIS IS THE ONLY FILE YOU EDIT AND SUBMIT.

 Build & run (no other files needed):
     make run
 or  g++ -Wall --std=c++17 MainProgram.cpp -o main && ./main

 The program compiles and runs from the start: unfinished
 functions just print a "not implemented" message in main().
 Push to GitHub to get your score (see 'Releases').

 YOUR TASKS  (about 45 minutes in total - do them in order)
   PART A - SIMPLE SORTS, O(n^2)                      (18 min)
     Q1 - selectionSort                    8 min  20 pts
     Q2 - insertionSort                   10 min  20 pts
   PART B - FAST SORTS, O(n log n)                    (27 min)
     Q3 - merge      (used by mergeSort)  15 min  30 pts
     Q4 - partition  (used by quickSort)  12 min  30 pts

 Every TODO has a full description above it: what the function
 does, a worked example, the steps, the special cases and the
 cost. Read it slowly, then write the code.

 RULES (the tests check them)
- every sort puts the numbers in ASCENDING order (smallest
     first), IN PLACE: you change the array you receive
- stay inside the array: only list[0] ... list[length - 1]
     (for merge / partition only list[first] ... list[last])
- Q3 uses ONE temporary array: new int[...] and delete[]
     Q1, Q2 and Q4 need no extra array
- no std::sort, std::vector, std::swap, std::merge,
     std::partition or other STL helpers in your solution
     (use the given swapItems)
- the code must compile with -Wall and C++17, no warnings
************************************************************/
#include <iostream>
#include <string>
#include <stdexcept>
#include <chrono>
using namespace std;

// ##########################################################
//  GIVEN HELPERS
// ##########################################################

// Exchange list[i] and list[j].
void swapItems(int list[], int i, int j) {
    int temp = list[i];
    list[i] = list[j];
    list[j] = temp;
}

// Print the list like  {5, 2, 9}  and go to the next line.
void printList(const int list[], int length) {
    cout << "{";
    for (int i = 0; i < length; i++) {
        if (i > 0) cout << ", ";
        cout << list[i];
    }
    cout << "}" << endl;
}


// ##########################################################
//  PART A - SIMPLE SORTS  (about n * n steps)
// ##########################################################

// ----------------------------------------------------------
// Q1 - Selection sort  (20 pts)                       O(n^2)
// ----------------------------------------------------------
void selectionSort(int list[], int length) {
    for (int i = 0; i < length - 1; i++) {
        int smallest = i;
        for (int j = i + 1; j < length; j++) {
            if (list[j] < list[smallest]) {
                smallest = j;
            }
        }
        swapItems(list, i, smallest);
    }
}

// ----------------------------------------------------------
// Q2 - Insertion sort  (20 pts)                       O(n^2)
// ----------------------------------------------------------
void insertionSort(int list[], int length) {
    for (int i = 1; i < length; i++) {
        int key = list[i];
        int j = i - 1;
        while (j >= 0 && list[j] > key) {
            list[j + 1] = list[j];
            j = j - 1;
        }
        list[j + 1] = key;
    }
}


// ##########################################################
//  PART B - FAST SORTS  (about n * log n steps)
// ##########################################################

// ----------------------------------------------------------
// Q3 - merge  (30 pts)                                  O(n)
// ----------------------------------------------------------
void merge(int list[], int first, int mid, int last) {
    int size = last - first + 1;
    int* temp = new int[size];

    int i = first;
    int j = mid + 1;
    int k = 0;

    while (i <= mid && j <= last) {
        if (list[i] <= list[j]) {
            temp[k] = list[i];
            i = i + 1;
        } else {
            temp[k] = list[j];
            j = j + 1;
        }
        k = k + 1;
    }

    while (i <= mid) {
        temp[k] = list[i];
        i = i + 1;
        k = k + 1;
    }

    while (j <= last) {
        temp[k] = list[j];
        j = j + 1;
        k = k + 1;
    }

    for (int idx = 0; idx < size; idx++) {
        list[first + idx] = temp[idx];
    }

    delete[] temp;
}

// ---------- given: merge sort (uses YOUR merge) ----------
void mergeSort(int list[], int first, int last) {
    if (first >= last)                 // 0 or 1 item: already sorted
        return;
    int mid = (first + last) / 2;
    mergeSort(list, first, mid);
    mergeSort(list, mid + 1, last);
    merge(list, first, mid, last);
}
void mergeSort(int list[], int length) {
    mergeSort(list, 0, length - 1);
}

// ----------------------------------------------------------
// Q4 - partition  (30 pts)                              O(n)
// ----------------------------------------------------------
int partition(int list[], int first, int last) {
    int pivot = list[last];
    int i = first - 1;

    for (int j = first; j <= last - 1; j++) {
        if (list[j] <= pivot) {
            i = i + 1;
            swapItems(list, i, j);
        }
    }

    swapItems(list, i + 1, last);
    return i + 1;
}

// ---------- given: quick sort (uses YOUR partition) ----------
void quickSort(int list[], int first, int last) {
    if (first >= last)                 // 0 or 1 item: already sorted
        return;
    int p = partition(list, first, last);
    quickSort(list, first, p - 1);
    quickSort(list, p + 1, last);
}
void quickSort(int list[], int length) {
    quickSort(list, 0, length - 1);
}


// ==========================================================
// EXAMPLE MAIN - try your functions here, add your own tests!
// (the tests compile this file without this main)
// ==========================================================
#ifndef AUTOGRADING

// fill the list with "random" numbers 0..99999 (same numbers for the same seed)
static void fillRandom(int list[], int length, unsigned seed) {
    for (int i = 0; i < length; i++) {
        seed = seed * 1103515245u + 12345u;
        list[i] = (int)((seed / 65536u) % 100000u);
    }
}

static bool isSorted(const int list[], int length) {
    for (int i = 1; i < length; i++)
        if (list[i - 1] > list[i])
            return false;
    return true;
}

// sort a small list and show it before / after
static void demo(const char* name, void (*sortFunction)(int[], int)) {
    int list[] = { 29, 10, 14, 37, 13, 5, 22, 10 };
    const int n = 8;
    cout << name << endl;
    cout << "  before: "; printList(list, n);
    try {
        sortFunction(list, n);
        cout << "  after : "; printList(list, n);
    } catch (const exception& e) { cout << "  " << e.what() << endl; }
}

// sort 20000 random numbers and show how long it took
static void timeIt(const char* name, void (*sortFunction)(int[], int)) {
    const int N = 20000;
    int* list = new int[N];
    fillRandom(list, N, 2024);
    cout << "  " << name << ": ";
    try {
        auto start = chrono::steady_clock::now();
        sortFunction(list, N);
        auto stop = chrono::steady_clock::now();
        long ms = (long)chrono::duration_cast<chrono::milliseconds>(stop - start).count();
        cout << ms << " ms   (sorted: " << (isSorted(list, N) ? "yes" : "NO") << ")" << endl;
    } catch (const exception& e) { cout << e.what() << endl; }
    delete[] list;
}

int main() {
    cout << "=== Q1-Q2: simple sorts on a small list ===" << endl;
    demo("selectionSort", selectionSort);
    demo("insertionSort", insertionSort);

    cout << "\n=== Q3: merge two sorted halves ===" << endl;
    try {
        int a[] = { 2, 8, 15, 3, 9, 20 };
        cout << "before (halves {2, 8, 15} and {3, 9, 20}): "; printList(a, 6);
        merge(a, 0, 2, 5);
        cout << "after merge(a, 0, 2, 5)                  : "; printList(a, 6);
        int b[] = { 29, 10, 14, 37, 13, 5, 22, 10 };
        mergeSort(b, 8);
        cout << "mergeSort of {29, 10, 14, 37, 13, 5, 22, 10}: "; printList(b, 8);
    } catch (const exception& e) { cout << e.what() << endl; }

    cout << "\n=== Q4: partition around the last item ===" << endl;
    try {
        int p[] = { 8, 3, 9, 1, 7, 5 };
        cout << "before (pivot = 5): "; printList(p, 6);
        int where = partition(p, 0, 5);
        cout << "after partition   : "; printList(p, 6);
        cout << "the pivot is at index " << where << endl;
        int q[] = { 29, 10, 14, 37, 13, 5, 22, 10 };
        quickSort(q, 8);
        cout << "quickSort of {29, 10, 14, 37, 13, 5, 22, 10}: "; printList(q, 8);
    } catch (const exception& e) { cout << e.what() << endl; }

    cout << "\n=== Speed: 20000 random numbers (your times will differ) ===" << endl;
    timeIt("selectionSort", selectionSort);
    timeIt("insertionSort", insertionSort);
    timeIt("mergeSort    ", mergeSort);
    timeIt("quickSort    ", quickSort);

    cout << "\n=== DONE ===  (push to GitHub to see your score)" << endl;
    return 0;
}
#endif
