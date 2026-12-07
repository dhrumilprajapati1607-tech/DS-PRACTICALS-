/*
 * Experiment No: 3.1
 * Subject: Data Structure (BE03000081)
 * Aim: Menu-driven program to implement operations on a Singly Linked List:
 *      (a) Insert a node at the front of the linked list.
 *      (b) Insert a node at the end of the linked list.
 *      (c) Insert a node such that linked list is in ascending order (according to INFO field).
 *      (d) Delete the first node of the linked list.
 *      (e) Delete a node before a specified position.
 *      (f) Delete a node after a specified position.
 */

#include <stdio.h>
#include <stdlib.h>

struct Node {
    int info;
    struct Node* next;
};

struct Node* head = NULL;

// Helper function to create a new node
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->info = data;
    newNode->next = NULL;
    return newNode;
}

// (a) Insert at the front
void insertFront(int data) {
    struct Node* newNode = createNode(data);
    newNode->next = head;
    head = newNode;
    printf("Inserted %d at the front.\n", data);
}

// (b) Insert at the end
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
    }
    printf("Inserted %d at the end.\n", data);
}

// (c) Insert in ascending order (according to INFO field)
void insertAscending(int data) {
    struct Node* newNode = createNode(data);
    if (head == NULL || head->info >= data) {
        newNode->next = head;
        head = newNode;
    } else {
        struct Node* current = head;
        while (current->next != NULL && current->next->info < data) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
    printf("Inserted %d in ascending order.\n", data);
}

// (d) Delete the first node
void deleteFirst() {
    if (head == NULL) {
        printf("List is empty! Underflow.\n");
        return;
    }
    struct Node* temp = head;
    head = head->next;
    printf("Deleted first node with value: %d\n", temp->info);
    free(temp);
}

// (e) Delete a node before a specified 1-based position
void deleteBeforePosition(int pos) {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }
    if (pos <= 1) {
        printf("Invalid position! No node exists before position %d.\n", pos);
        return;
    }
    if (pos == 2) {
        deleteFirst();
        return;
    }
    struct Node* prev = NULL;
    struct Node* curr = head;
    int count = 1;

    // Traverse to (pos - 1)th node while tracking (pos - 2)th node
    while (curr != NULL && count < pos - 1) {
        prev = curr;
        curr = curr->next;
        count++;
    }

    if (curr == NULL) {
        printf("Position %d is out of bounds!\n", pos);
        return;
    }

    prev->next = curr->next;
    printf("Deleted node before position %d (value: %d).\n", pos, curr->info);
    free(curr);
}

// (f) Delete a node after a specified 1-based position
void deleteAfterPosition(int pos) {
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }
    if (pos < 1) {
        printf("Invalid position!\n");
        return;
    }

    struct Node* curr = head;
    int count = 1;

    while (curr != NULL && count < pos) {
        curr = curr->next;
        count++;
    }

    if (curr == NULL || curr->next == NULL) {
        printf("No node exists after position %d!\n", pos);
        return;
    }

    struct Node* temp = curr->next;
    curr->next = temp->next;
    printf("Deleted node after position %d (value: %d).\n", pos, temp->info);
    free(temp);
}

// Display the linked list
void display() {
    if (head == NULL) {
        printf("Linked List is empty.\n");
        return;
    }
    struct Node* temp = head;
    printf("Linked List: ");
    while (temp != NULL) {
        printf("%d -> ", temp->info);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    int choice, data, pos;

    while (1) {
        printf("\n--- Singly Linked List Operations ---\n");
        printf("1. Insert at Front\n");
        printf("2. Insert at End\n");
        printf("3. Insert in Ascending Order\n");
        printf("4. Delete First Node\n");
        printf("5. Delete Node Before Specified Position\n");
        printf("6. Delete Node After Specified Position\n");
        printf("7. Display List\n");
        printf("8. Exit\n");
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
                printf("Enter value to insert: ");
                scanf("%d", &data);
                insertAscending(data);
                break;
            case 4:
                deleteFirst();
                break;
            case 5:
                printf("Enter position (1-based): ");
                scanf("%d", &pos);
                deleteBeforePosition(pos);
                break;
            case 6:
                printf("Enter position (1-based): ");
                scanf("%d", &pos);
                deleteAfterPosition(pos);
                break;
            case 7:
                display();
                break;
            case 8:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
