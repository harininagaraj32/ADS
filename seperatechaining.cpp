#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

// Node structure for linked list
typedef struct Node {
    int data;
    struct Node* next;
} Node;

// Hash table: array of linked lists
Node* hashTable[SIZE];

// Initialize hash table
void init() {
    for (int i = 0; i < SIZE; i++) {
        hashTable[i] = NULL;
    }
}

// Create a new node
Node* createNode(int key) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = key;
    newNode->next = NULL;
    return newNode;
}

// Insert using Separate Chaining
void insert(int key) {
    int index = key % SIZE;
    Node* newNode = createNode(key);

    // Insert at beginning of linked list
    newNode->next = hashTable[index];
    hashTable[index] = newNode;
}

// Display hash table
void display() {
    for (int i = 0; i < SIZE; i++) {
        printf("Index %d: ", i);
        Node* temp = hashTable[i];

        while (temp != NULL) {
            printf("%d -> ", temp->data);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

// Free memory
void freeTable() {
    for (int i = 0; i < SIZE; i++) {
        Node* temp = hashTable[i];
        while (temp != NULL) {
            Node* toDelete = temp;
            temp = temp->next;
            free(toDelete);
        }
    }
}

int main() {
    int keys[] = {23, 43, 13, 27, 39, 14, 19, 29};
    int n = sizeof(keys) / sizeof(keys[0]);

    init();

    for (int i = 0; i < n; i++) {
        insert(keys[i]);
    }

    display();

    freeTable(); // Clean up memory
    return 0;
}

