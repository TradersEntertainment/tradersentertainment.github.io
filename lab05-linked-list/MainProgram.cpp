/************************************************************
 * CMP2003 - Data Structures
 * LAB 5 - Linked List  (linkedListType)
 * ------------------------------------------------------------
 * THIS IS THE ONLY FILE YOU EDIT AND SUBMIT.
 *
 * Build & run (no other files needed):
 *      make run
 * or   g++ -Wall --std=c++17 MainProgram.cpp -o main && ./main
 *
 * The program compiles and runs from the start: unfinished
 * functions just print a "not implemented" message in main().
 * Check your score any time with:  make grade
 *
 * YOUR TASKS  (edit ONLY the 8 functions marked TODO below)
 *   Task 1 - insertFirst / insertLast         15 pts
 *   Task 2 - insertAt(int index, item)        15 pts
 *   Task 3 - removeAt(int index)              20 pts
 *   Task 4 - removeAll(const Type& item)      20 pts
 *   Task 5 - deep copy: copyList / operator=  15 pts
 *   Task 6 - reverse()                        15 pts
 *
 * THE RULES THE AUTOGRADER CHECKS IN EVERY TEST
 *   - first, last and count must always be correct:
 *       * empty list    -> first == last == nullptr, count == 0
 *       * otherwise     -> last points to the final node and
 *                          last->link == nullptr
 *   - every node you remove must be deleted (no memory leaks)
 *   - reverse() must NOT create or delete nodes: it only
 *     changes links
 *   - insertLast must be O(1): use `last`, don't walk the list
 *   - big lists (up to 1,000,000 nodes) must finish in time,
 *     så think about the Big-O of your solution
 *   - no std::vector, std::list or other STL containers
 ************************************************************/
#include <iostream>
#include <cassert>
#include <stdexcept>
using namespace std;

// ==========================================================
// NODE  (given)
// ==========================================================
template <class Type>
struct nodeType {
    Type info;                   // the data
    nodeType<Type>* link;    // pointer to the next node (nullptr = end)
};

// ==========================================================
// CLASS
// ==========================================================
template <class Type>
class linkedListType {
public:
    // ---------- given (already working) ----------
    linkedListType();
    linkedListType(const linkedListType<Type>& otherList);   // deep copy
    ~linkedListType();

    void initializeList();
    bool isEmptyList() const;
    int  length() const;
    void print() const;
    void destroyList();
    Type front() const;
    Type back() const;
    bool search(const Type& searchItem) const;
    void deleteNode(const Type& deleteItem);

    // ---------- YOUR TASKS ----------
    void insertFirst(const Type& newItem);            // Task 1
    void insertLast(const Type& newItem);             // Task 1
    void insertAt(int index, const Type& newItem);    // Task 2
    void removeAt(int index);                         // Task 3
    int  removeAll(const Type& item);                 // Task 4
    const linkedListType<Type>& operator=(const linkedListType<Type>& otherList);   // Task 5
    void reverse();                                   // Task 6

protected:
    void copyList(const linkedListType<Type>& otherList);   // Task 5 (used by the copy constructor and operator=)

    int count;                   // number of nodes
    nodeType<Type>* first;     // pointer to the first node
    nodeType<Type>* last;      // pointer to the last node
};

// ==========================================================
// PROVIDED IMPLEMENTATIONS (already working - do not change)
// ==========================================================
template <class Type>
linkedListType<Type>::linkedListType() {
    first = nullptr;
    last = nullptr;
    count = 0;
}

template <class Type>
linkedListType<Type>::linkedListType(const linkedListType<Type>& otherList) {
    first = nullptr;
    last = nullptr;
    count = 0;
    copyList(otherList);                     // your Task 5
}

template <class Type>
linkedListType<Type>::~linkedListType() {
    destroyList();
}

template <class Type>
void linkedListType<Type>::initializeList() {
    destroyList();
}

template <class Type>
bool linkedListType<Type>::isEmptyList() const {
    return first == nullptr;
}

template <class Type>
int linkedListType<Type>::length() const {
    return count;
}

template <class Type>
void linkedListType<Type>::print() const {
    for (nodeType<Type>* cur = first; cur != nullptr; cur = cur->link)
        cout << cur->info << " ";
}

template <class Type>
void linkedListType<Type>::destroyList() {
    while (first != nullptr) {
        nodeType<Type>* temp = first;
        first = first->link;
        delete temp;
    }
    last = nullptr;
    count = 0;
}

template <class Type>
Type linkedListType<Type>::front() const {
    assert(first != nullptr);
    return first->info;
}

template <class Type>
Type linkedListType<Type>::back() const {
    assert(last != nullptr);
    return last->info;
}

template <class Type>
bool linkedListType<Type>::search(const Type& searchItem) const {
    for (nodeType<Type>* cur = first; cur != nullptr; cur = cur->link)
        if (cur->info == searchItem)
            return true;
    return false;
}

template <class Type>
void linkedListType<Type>::deleteNode(const Type& deleteItem) {
    if (first == nullptr) {
        cerr << "Cannot delete from an empty list." << endl;
        return;
    }
    if (first->info == deleteItem) {              // delete the first node
        nodeType<Type>* current = first;
        first = first->link;
        if (first == nullptr)
            last = nullptr;
        delete current;
        count--;
        return;
    }
    nodeType<Type>* trailCurrent = first;          // node before current
    nodeType<Type>* current = first->link;
    while (current != nullptr && !(current->info == deleteItem)) {
        trailCurrent = current;
        current = current->link;
    }
    if (current == nullptr) {
        cerr << "The item to be deleted is not in the list." << endl;
        return;
    }
    trailCurrent->link = current->link;
    if (current == last)
        last = trailCurrent;
    delete current;
    count--;
}

// ==========================================================
// YOUR WORK STARTS HERE
// ==========================================================

// ----------------------------------------------------------
// Task 1a - insertFirst  (7 pts)
// ----------------------------------------------------------
template <class Type>
void linkedListType<Type>::insertFirst(const Type& newItem) {
    nodeType<Type>* newNode = new nodeType<Type>;
    newNode->info = newItem;
    newNode->link = first;
    
    first = newNode;
    if (last == nullptr) {
        last = newNode;
    }
    count++;
}

// ----------------------------------------------------------
// Task 1b - insertLast  (8 pts)
// ----------------------------------------------------------
template <class Type>
void linkedListType<Type>::insertLast(const Type& newItem) {
    nodeType<Type>* newNode = new nodeType<Type>;
    newNode->info = newItem;
    newNode->link = nullptr;

    if (first == nullptr) {
        first = newNode;
        last = newNode;
    } else {
        last->link = newNode;
        last = newNode;
    }
    count++;
}

// ----------------------------------------------------------
// Task 2 - insertAt  (15 pts)
// ----------------------------------------------------------
template <class Type>
void linkedListType<Type>::insertAt(int index, const Type& newItem) {
    if (index < 0 || index > count) {
        cerr << "Error: invalid index for insertAt." << endl;
        return;
    }

    if (index == 0) {
        insertFirst(newItem);
    } else if (index == count) {
        insertLast(newItem);
    } else {
        nodeType<Type>* current = first;
        for (int i = 0; i < index - 1; ++i) {
            current = current->link;
        }
        nodeType<Type>* newNode = new nodeType<Type>;
        newNode->info = newItem;
        newNode->link = current->link;
        current->link = newNode;
        count++;
    }
}

// ----------------------------------------------------------
// Task 3 - removeAt  (20 pts)
// ----------------------------------------------------------
template <class Type>
void linkedListType<Type>::removeAt(int index) {
    if (index < 0 || index >= count) {
        cerr << "Error: invalid index for removeAt." << endl;
        return;
    }

    if (index == 0) {
        nodeType<Type>* temp = first;
        first = first->link;
        if (first == nullptr) {
            last = nullptr;
        }
        delete temp;
        count--;
    } else {
        nodeType<Type>* trailCurrent = first;
        for (int i = 0; i < index - 1; ++i) {
            trailCurrent = trailCurrent->link;
        }
        nodeType<Type>* current = trailCurrent->link;
        trailCurrent->link = current->link;
        
        if (current == last) {
            last = trailCurrent;
        }
        
        delete current;
        count--;
    }
}

// ----------------------------------------------------------
// Task 4 - removeAll  (20 pts)
// ----------------------------------------------------------
template <class Type>
int linkedListType<Type>::removeAll(const Type& item) {
    int removedCount = 0;

    // Remove matching items from the front
    while (first != nullptr && first->info == item) {
        nodeType<Type>* temp = first;
        first = first->link;
        delete temp;
        count--;
        removedCount++;
    }

    if (first == nullptr) {
        last = nullptr;
        return removedCount;
    }

    // Remove matching items in the middle/end
    nodeType<Type>* prev = first;
    while (prev->link != nullptr) {
        if (prev->link->info == item) {
            nodeType<Type>* temp = prev->link;
            prev->link = temp->link;
            
            if (temp == last) {
                last = prev;
            }
            
            delete temp;
            count--;
            removedCount++;
        } else {
            prev = prev->link;
        }
    }

    return removedCount;
}

// ----------------------------------------------------------
// Task 5a - copyList  (deep copy helper)
// ----------------------------------------------------------
template <class Type>
void linkedListType<Type>::copyList(const linkedListType<Type>& otherList) {
    nodeType<Type>* current = otherList.first;
    while (current != nullptr) {
        insertLast(current->info);
        current = current->link;
    }
}

// ----------------------------------------------------------
// Task 5b - operator=  (deep copy)
// ----------------------------------------------------------
template <class Type>
const linkedListType<Type>& linkedListType<Type>::operator=(const linkedListType<Type>& otherList) {
    if (this != &otherList) {
        destroyList();
        copyList(otherList);
    }
    return *this;
}

// ----------------------------------------------------------
// Task 6 - reverse  (15 pts)
// ----------------------------------------------------------
template <class Type>
void linkedListType<Type>::reverse() {
    if (first == nullptr || first->link == nullptr) {
        return; // Empty or 1 element, nothing to reverse
    }

    nodeType<Type>* prev = nullptr;
    nodeType<Type>* current = first;
    nodeType<Type>* next = nullptr;

    last = first; // The old first will become the new last

    while (current != nullptr) {
        next = current->link;
        current->link = prev;
        prev = current;
        current = next;
    }

    first = prev; // The old last becomes the new first
}

// ==========================================================
// YOUR WORK ENDS HERE
// ==========================================================

// ==========================================================
// EXAMPLE MAIN - try your functions here, add your own tests!
// ==========================================================
#ifndef AUTOGRADING

template <class Type>
void show(const char* label, const linkedListType<Type>& list) {
    cout << label << "{ ";
    list.print();
    cout << "}  (size " << list.length() << ")" << endl;
}

int main() {
    // ---------------- Task 1 ----------------
    cout << "=== Task 1: insertFirst / insertLast ===" << endl;
    try {
        linkedListType<int> z;
        z.insertLast(20);
        z.insertLast(30);
        z.insertFirst(10);
        show("20, 30, then 10 : ", z);       
        cout << "front / back    : " << z.front() << " / " << z.back() << endl;   
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    // ---------------- Task 2 ----------------
    cout << "\n=== Task 2: insertAt ===" << endl;
    try {
        linkedListType<int> a;
        for (int x : {10, 20, 30}) a.insertLast(x);
        show("before          : ", a);
        a.insertAt(1, 99);
        show("insertAt(1, 99) : ", a);        
        a.insertAt(0, 5);
        show("insertAt(0, 5)  : ", a);        
        a.insertAt(5, 77);
        show("insertAt(5, 77) : ", a);        
        cout << "back()          : " << a.back() << endl;   
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    // ---------------- Task 3 ----------------
    cout << "\n=== Task 3: removeAt ===" << endl;
    try {
        linkedListType<int> b;
        for (int x : {10, 20, 30, 40}) b.insertLast(x);
        show("before          : ", b);
        b.removeAt(1);
        show("removeAt(1)     : ", b);        
        b.removeAt(2);
        show("removeAt(2)     : ", b);        
        b.insertLast(99);
        show("insertLast(99)  : ", b);        
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    // ---------------- Task 4 ----------------
    cout << "\n=== Task 4: removeAll ===" << endl;
    try {
        linkedListType<int> c;
        for (int x : {7, 5, 7, 7, 3, 7}) c.insertLast(x);
        show("before          : ", c);
        int removed = c.removeAll(7);
        show("removeAll(7)    : ", c);        
        cout << "removed         : " << removed << endl;   
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    // ---------------- Task 5 ----------------
    cout << "\n=== Task 5: deep copy ===" << endl;
    try {
        linkedListType<int> original;
        for (int x : {1, 2, 3}) original.insertLast(x);
        linkedListType<int> copy1(original);            
        linkedListType<int> copy2;
        copy2.insertLast(100);
        copy2 = original;                              
        copy1.insertLast(4);                           
        copy2.insertFirst(0);                          
        original = original;                           
        show("original        : ", original);            
        show("copy1 + 4       : ", copy1);              
        show("0 + copy2       : ", copy2);              
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    // ---------------- Task 6 ----------------
    cout << "\n=== Task 6: reverse ===" << endl;
    try {
        linkedListType<int> d;
        for (int x : {1, 2, 3, 4, 5}) d.insertLast(x);
        show("before          : ", d);
        d.reverse();
        show("reverse()       : ", d);        
        cout << "front / back    : " << d.front() << " / " << d.back() << endl;   
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    cout << "\n=== DONE ===  (run 'make grade' to see your score)" << endl;
    return 0;
}
#endif
