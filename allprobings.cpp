#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

/* ---------- OPEN ADDRESSING ---------- */
int HashTable[SIZE];

void initHashTable()
{
    for (int i = 0; i < SIZE; i++)
        HashTable[i] = -1;
}

int hash1(int key)
{
    return key % SIZE;
}

int hash2(int key)
{
    return 7 - (key % 7);   // step size for double hashing
}

/* Linear Probing */
void linearProbing(int key)
{
    int index = hash1(key);
    while (HashTable[index] != -1)
        index = (index + 1) % SIZE;

    HashTable[index] = key;
}

/* Quadratic Probing */
void quadraticProbing(int key)
{
    int index = hash1(key);
    int i = 1;
    while (HashTable[index] != -1)
    {
        index = (hash1(key) + i * i) % SIZE;
        i++;
    }
    HashTable[index] = key;
}

/* Double Hashing */
void doubleHashing(int key)
{
    int index = hash1(key);
    int step = hash2(key);

    while (HashTable[index] != -1)
        index = (index + step) % SIZE;

    HashTable[index] = key;
}

void displayHashTable()
{
    for (int i = 0; i < SIZE; i++)
    {
        if (HashTable[i] == -1)
            printf("%d : Empty\n", i);
        else
            printf("%d : %d\n", i, HashTable[i]);
    }
}

/* ---------- SEPARATE CHAINING ---------- */
struct Node
{
    int data;
    struct Node *next;
};

struct Node *Chain[SIZE];

void initChain()
{
    for (int i = 0; i < SIZE; i++)
        Chain[i] = NULL;
}

void separateChaining(int key)
{
    int index = hash1(key);
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));

    newNode->data = key;
    newNode->next = Chain[index];
    Chain[index] = newNode;
}

void displayChain()
{
    for (int i = 0; i < SIZE; i++)
    {
        printf("%d : ", i);
        struct Node *temp = Chain[i];
        while (temp != NULL)
        {
            printf("%d -> ", temp->data);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

/* ---------- MAIN ---------- */
int main()
{
    int ch, key, n;

    printf("\nHashing Collision Resolution Techniques\n");
    printf("1. Linear Probing\n");
    printf("2. Quadratic Probing\n");
    printf("3. Double Hashing\n");
    printf("4. Separate Chaining\n");
    printf("Enter your choice: ");
    scanf("%d", &ch);

    printf("Enter number of elements: ");
    scanf("%d", &n);

    switch (ch)
    {
    case 1:
        initHashTable();
        printf("Enter elements:\n");
        for (int i = 0; i < n; i++)
        {
            scanf("%d", &key);
            linearProbing(key);
        }
        displayHashTable();
        break;

    case 2:
        initHashTable();
        printf("Enter elements:\n");
        for (int i = 0; i < n; i++)
        {
            scanf("%d", &key);
            quadraticProbing(key);
        }
        displayHashTable();
        break;

    case 3:
        initHashTable();
        printf("Enter elements:\n");
        for (int i = 0; i < n; i++)
        {
            scanf("%d", &key);
            doubleHashing(key);
        }
        displayHashTable();
        break;

    case 4:
        initChain();
        printf("Enter elements:\n");
        for (int i = 0; i < n; i++)
        {
            scanf("%d", &key);
            separateChaining(key);
        }
        displayChain();
        break;

    default:
        printf("Invalid choice!\n");
    }

    return 0;
}

