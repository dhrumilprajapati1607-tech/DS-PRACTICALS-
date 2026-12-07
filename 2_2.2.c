/*
 * Experiment No: 2.2
 * Subject: Data Structure (BE03000081)
 * Aim: Write a program to implement Circular Queue using arrays that performs
 *      following operations: (a) INSERT  (b) DELETE  (c) DISPLAY
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX 5

int cqueue[MAX];
int front = -1;
int rear = -1;

// (a) INSERT: Insert an element circularly at the rear
void insert(int value) {
    if ((front == 0 && rear == MAX - 1) || ((rear + 1) % MAX == front)) {
        printf("Circular Queue Overflow! Cannot insert %d.\n", value);
        return;
    }
    if (front == -1) {
        front = rear = 0;
    } else {
        rear = (rear + 1) % MAX;
    }
    cqueue[rear] = value;
    printf("Inserted %d into the circular queue.\n", value);
}

// (b) DELETE: Remove an element circularly from the front
void deleteElem() {
    if (front == -1) {
        printf("Circular Queue Underflow! Queue is empty.\n");
        return;
    }
    printf("Deleted element: %d\n", cqueue[front]);
    if (front == rear) {
        front = rear = -1; // Queue becomes empty
    } else {
        front = (front + 1) % MAX;
    }
}

// (c) DISPLAY: Display all elements from front to rear in circular order
void display() {
    if (front == -1) {
        printf("Circular Queue is empty.\n");
        return;
    }
    printf("Circular Queue (Front to Rear): ");
    int i = front;
    while (1) {
        printf("%d ", cqueue[i]);
        if (i == rear) {
            break;
        }
        i = (i + 1) % MAX;
    }
    printf("\n");
}

int main() {
    int choice, value;

    while (1) {
        printf("\n--- Circular Queue Using Array ---\n");
        printf("1. INSERT\n");
        printf("2. DELETE\n");
        printf("3. DISPLAY\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &value);
                insert(value);
                break;
            case 2:
                deleteElem();
                break;
            case 3:
                display();
                break;
            case 4:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
