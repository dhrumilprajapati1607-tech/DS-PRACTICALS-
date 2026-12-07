/*
 * Experiment No: 10.1
 * Subject: Data Structure (BE03000081)
 * Aim: Write a program to create hash table and handle the collision using linear probing.
 */

#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 10
#define EMPTY -1
#define DELETED -2

int hashTable[TABLE_SIZE];

// Initialize hash table slots to EMPTY
void initTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        hashTable[i] = EMPTY;
    }
}

// Division-method hash function
int hashFunction(int key) {
    int idx = key % TABLE_SIZE;
    return (idx < 0) ? idx + TABLE_SIZE : idx;
}

// Insert key using Linear Probing for collision resolution
void insert(int key) {
    int index = hashFunction(key);
    int originalIndex = index;
    int i = 0;

    while (i < TABLE_SIZE) {
        int probeIndex = (originalIndex + i) % TABLE_SIZE;
        if (hashTable[probeIndex] == EMPTY || hashTable[probeIndex] == DELETED) {
            hashTable[probeIndex] = key;
            if (i == 0) {
                printf("Inserted %d at index %d.\n", key, probeIndex);
            } else {
                printf("Collision at index %d! Inserted %d at index %d after %d probe(s).\n",
                       originalIndex, key, probeIndex, i);
            }
            return;
        }
        if (hashTable[probeIndex] == key) {
            printf("Key %d already exists at index %d.\n", key, probeIndex);
            return;
        }
        i++;
    }
    printf("Hash Table Overflow! Cannot insert %d.\n", key);
}

// Search key in hash table using Linear Probing
int search(int key) {
    int originalIndex = hashFunction(key);
    int i = 0;

    while (i < TABLE_SIZE) {
        int probeIndex = (originalIndex + i) % TABLE_SIZE;
        if (hashTable[probeIndex] == EMPTY) {
            return -1; // Key cannot exist beyond an EMPTY slot
        }
        if (hashTable[probeIndex] == key) {
            return probeIndex;
        }
        i++;
    }
    return -1;
}

// Delete key from hash table
void deleteKey(int key) {
    int index = search(key);
    if (index == -1) {
        printf("Key %d not found in hash table.\n", key);
        return;
    }
    hashTable[index] = DELETED;
    printf("Deleted key %d from index %d.\n", key, index);
}

// Display the hash table
void display() {
    printf("\n--- Hash Table (Size = %d) ---\n", TABLE_SIZE);
    for (int i = 0; i < TABLE_SIZE; i++) {
        printf("Index [%d]: ", i);
        if (hashTable[i] == EMPTY) {
            printf("EMPTY\n");
        } else if (hashTable[i] == DELETED) {
            printf("DELETED\n");
        } else {
            printf("%d\n", hashTable[i]);
        }
    }
}

int main() {
    int choice, key;
    initTable();

    while (1) {
        printf("\n--- Hash Table with Linear Probing ---\n");
        printf("1. Insert Key\n");
        printf("2. Search Key\n");
        printf("3. Delete Key\n");
        printf("4. Display Hash Table\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter key to insert: ");
                scanf("%d", &key);
                insert(key);
                break;
            case 2:
                printf("Enter key to search: ");
                scanf("%d", &key);
                int pos = search(key);
                if (pos != -1) {
                    printf("Key %d found at index %d.\n", key, pos);
                } else {
                    printf("Key %d not found.\n", key);
                }
                break;
            case 3:
                printf("Enter key to delete: ");
                scanf("%d", &key);
                deleteKey(key);
                break;
            case 4:
                display();
                break;
            case 5:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
