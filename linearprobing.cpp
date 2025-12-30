// Linear Probing in Hash Table
#include <stdio.h>
#define SIZE 10

int hashtable[SIZE];

// Initialize hash table
void init() {
    for (int i = 0; i < SIZE; i++) {
        hashtable[i] = -1;   // -1 means empty slot
    }
}

// Insert using Linear Probing
void insert(int key) {
    int index = key % SIZE;

    // Find next available slot
    while (hashtable[index] != -1) {
        index = (index + 1) % SIZE;
    }
    hashtable[index] = key;
}

// Display hash table
void display() {
    printf("Hashtable:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d -> %d\n", i, hashtable[i]);
    }
}

int main() {
    int keys[] = {23, 43, 13, 27, 39};
    int n = sizeof(keys) / sizeof(keys[0]);  // safer than hardcoding 5

    init();

    // ? Correct for loop
    for (int i = 0; i < n; i++) {
        insert(keys[i]);
    }

    display();
    return 0;
}
