/*
 * Experiment No: 4.1
 * Subject: Data Structure (BE03000081)
 * Aim: Write a program to implement following operations on the doubly linked list:
 *      (a) Insert a node at the front of the linked list.
 *      (b) Insert a node at the end of the linked list.
 *      (c) Delete a last node of the linked list.
 *      (d) Delete a node before specified position.
 */

#include <stdio.h>
#include <stdlib.h>

struct Node {
    int info;
    struct Node* prev;
    struct Node* next;
};

struct Node* head = NULL;

// Helper function to create a new doubly linked list node
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->info = data;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

// (a) Insert a node at the front of the doubly linked list
void insertFront(int data) {
    struct Node* newNode = createNode(data);
    if (head == NULL) {
        head = newNode;
    } else {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
    printf("Inserted %d at the front.\n", data);
}

// (b) Insert a node at the end of the doubly linked list
void insertEnd(int data) {
    struct Node* newNode = createNode(data);
    if (head == NULL) {
        head = newNode;
    } else {
        struct Node* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
        newNode->prev = temp;
    }
    printf("Inserted %d at the end.\n", data);
}

// (c) Delete the last node of the doubly linked list
void deleteLast() {
    if (head == NULL) {
        printf("List is empty! Underflow.\n");
        return;
    }
    if (head->next == NULL) {
        printf("Deleted last node with value: %d\n", head->info);
        free(head);
        head = NULL;
        return;
    }
    struct Node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    printf("Deleted last node with value: %d\n", temp->info);
    temp->prev->next = NULL;
    free(temp);
}

// (d) Delete a node before a specified 1-based position
void deleteBeforePosition(int pos) {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }
    if (pos <= 1) {
        printf("Invalid position! No node exists before position %d.\n", pos);
        return;
    }

    struct Node* curr = head;
    int count = 1;

    // Move curr to the specified position
    while (curr != NULL && count < pos) {
        curr = curr->next;
        count++;
    }

    if (curr == NULL) {
        printf("Position %d is out of bounds!\n", pos);
        return;
    }

    struct Node* target = curr->prev;
    if (target == NULL) {
        printf("No node exists before position %d.\n", pos);
        return;
    }

    printf("Deleted node before position %d (value: %d).\n", pos, target->info);

    if (target == head) {
        // Deleting the first node
        head = curr;
        curr->prev = NULL;
    } else {
        // Deleting an intermediate node
        target->prev->next = curr;
        curr->prev = target->prev;
    }

    free(target);
}

// Display doubly linked list forward and backward
void display() {
    if (head == NULL) {
        printf("Doubly Linked List is empty.\n");
        return;
    }
    struct Node* temp = head;
    struct Node* last = NULL;

    printf("Forward : NULL <- ");
    while (temp != NULL) {
        printf("%d", temp->info);
        if (temp->next != NULL) {
            printf(" <-> ");
        }
        last = temp;
        temp = temp->next;
    }
    printf(" -> NULL\n");

    printf("Backward: NULL <- ");
    while (last != NULL) {
        printf("%d", last->info);
        if (last->prev != NULL) {
            printf(" <-> ");
        }
        last = last->prev;
    }
    printf(" -> NULL\n");
}

int main() {
    int choice, data, pos;

    while (1) {
        printf("\n--- Doubly Linked List Operations ---\n");
        printf("1. Insert at Front\n");
        printf("2. Insert at End\n");
        printf("3. Delete Last Node\n");
        printf("4. Delete Node Before Specified Position\n");
        printf("5. Display List (Forward & Backward)\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &data);
                insertFront(data);
                break;
            case 2:
                printf("Enter value to insert: ");
                scanf("%d", &data);
                insertEnd(data);
                break;
            case 3:
                deleteLast();
                break;
            case 4:
                printf("Enter position (1-based): ");
                scanf("%d", &pos);
                deleteBeforePosition(pos);
                break;
            case 5:
                display();
                break;
            case 6:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
