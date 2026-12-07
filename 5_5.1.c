/*
 * Experiment No: 5.1
 * Subject: Data Structure (BE03000081)
 * Aim: Write a program to implement following operations on the circular linked list:
 *      (a) Insert a node at the end of the linked list.
 *      (b) Insert a node before specified position.
 *      (c) Delete a first node of the linked list.
 *      (d) Delete a node after specified position.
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

// (a) Insert a node at the end of the circular linked list
void insertEnd(int data) {
    struct Node* newNode = createNode(data);
    if (head == NULL) {
        head = newNode;
        newNode->next = head;
    } else {
        struct Node* temp = head;
        while (temp->next != head) {
            temp = temp->next;
        }
        temp->next = newNode;
        newNode->next = head;
    }
    printf("Inserted %d at the end.\n", data);
}

// (b) Insert a node before a specified 1-based position
void insertBeforePosition(int data, int pos) {
    if (pos < 1) {
        printf("Invalid position! Position must be >= 1.\n");
        return;
    }

    if (head == NULL) {
        if (pos == 1) {
            insertEnd(data);
        } else {
            printf("List is empty! Cannot insert before position %d.\n", pos);
        }
        return;
    }

    struct Node* newNode = createNode(data);

    // Inserting before position 1 means inserting as the new first node
    if (pos == 1) {
        struct Node* last = head;
        while (last->next != head) {
            last = last->next;
        }
        newNode->next = head;
        last->next = newNode;
        head = newNode;
        printf("Inserted %d before position 1 (new head).\n", data);
        return;
    }

    struct Node* curr = head;
    int count = 1;

    // Traverse to (pos - 1)th node
    while (curr->next != head && count < pos - 1) {
        curr = curr->next;
        count++;
    }

    if (count != pos - 1) {
        printf("Position %d is out of bounds!\n", pos);
        free(newNode);
        return;
    }

    newNode->next = curr->next;
    curr->next = newNode;
    printf("Inserted %d before position %d.\n", data, pos);
}

// (c) Delete the first node of the circular linked list
void deleteFirst() {
    if (head == NULL) {
        printf("List is empty! Underflow.\n");
        return;
    }

    struct Node* temp = head;

    // If there is only one node in the list
    if (head->next == head) {
        printf("Deleted first node with value: %d\n", temp->info);
        free(temp);
        head = NULL;
        return;
    }

    struct Node* last = head;
    while (last->next != head) {
        last = last->next;
    }

    head = head->next;
    last->next = head;
    printf("Deleted first node with value: %d\n", temp->info);
    free(temp);
}

// (d) Delete a node after a specified 1-based position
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

    while (curr->next != head && count < pos) {
        curr = curr->next;
        count++;
    }

    if (count != pos) {
        printf("Position %d is out of bounds!\n", pos);
        return;
    }

    // If curr is the last node, there is no subsequent node before wrapping around
    if (curr->next == head) {
        printf("No node exists after position %d (end of list reached).\n", pos);
        return;
    }

    struct Node* temp = curr->next;
    curr->next = temp->next;
    printf("Deleted node after position %d (value: %d).\n", pos, temp->info);
    free(temp);
}

// Display the circular linked list
void display() {
    if (head == NULL) {
        printf("Circular Linked List is empty.\n");
        return;
    }
    struct Node* temp = head;
    printf("Circular Linked List: ");
    do {
        printf("%d -> ", temp->info);
        temp = temp->next;
    } while (temp != head);
    printf("(head: %d)\n", head->info);
}

int main() {
    int choice, data, pos;

    while (1) {
        printf("\n--- Circular Linked List Operations ---\n");
        printf("1. Insert at End\n");
        printf("2. Insert Before Specified Position\n");
        printf("3. Delete First Node\n");
        printf("4. Delete Node After Specified Position\n");
        printf("5. Display List\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &data);
                insertEnd(data);
                break;
            case 2:
                printf("Enter value to insert: ");
                scanf("%d", &data);
                printf("Enter position (1-based): ");
                scanf("%d", &pos);
                insertBeforePosition(data, pos);
                break;
            case 3:
                deleteFirst();
                break;
            case 4:
                printf("Enter position (1-based): ");
                scanf("%d", &pos);
                deleteAfterPosition(pos);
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
