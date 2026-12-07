/*
 * Experiment No: 1.2
 * Subject: Data Structure (BE03000081)
 * Aim: Implement a program for stack that performs following operations using array:
 *      (a) PUSH  (b) POP  (c) PEEP  (d) CHANGE  (e) DISPLAY
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX 5

int stack[MAX];
int top = -1;

// (a) PUSH: Insert an element at the top of the stack
void push(int value) {
    if (top == MAX - 1) {
        printf("Stack Overflow! Cannot push %d.\n", value);
        return;
    }
    stack[++top] = value;
    printf("Pushed %d onto the stack.\n", value);
}

// (b) POP: Remove and return the top element of the stack
void pop() {
    if (top == -1) {
        printf("Stack Underflow! Stack is empty.\n");
        return;
    }
    printf("Popped element: %d\n", stack[top--]);
}

// (c) PEEP: View the i-th element from the top of the stack (1-based)
void peep(int pos) {
    int index = top - pos + 1;
    if (pos <= 0 || index < 0 || index > top) {
        printf("Invalid position %d from top!\n", pos);
        return;
    }
    printf("Element at position %d from top is: %d\n", pos, stack[index]);
}

// (d) CHANGE: Update the i-th element from the top of the stack (1-based)
void change(int pos, int newValue) {
    int index = top - pos + 1;
    if (pos <= 0 || index < 0 || index > top) {
        printf("Invalid position %d from top!\n", pos);
        return;
    }
    int oldValue = stack[index];
    stack[index] = newValue;
    printf("Changed element at position %d from %d to %d.\n", pos, oldValue, newValue);
}

// (e) DISPLAY: Print all elements from top to bottom
void display() {
    if (top == -1) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Stack elements (Top to Bottom):\n");
    for (int i = top; i >= 0; i--) {
        printf("| %d |\n", stack[i]);
    }
    printf("-----\n");
}

int main() {
    int choice, value, pos;

    while (1) {
        printf("\n--- Stack Operations Using Array ---\n");
        printf("1. PUSH\n");
        printf("2. POP\n");
        printf("3. PEEP\n");
        printf("4. CHANGE\n");
        printf("5. DISPLAY\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to push: ");
                scanf("%d", &value);
                push(value);
                break;
            case 2:
                pop();
                break;
            case 3:
                printf("Enter position from top (1-based): ");
                scanf("%d", &pos);
                peep(pos);
                break;
            case 4:
                printf("Enter position from top (1-based): ");
                scanf("%d", &pos);
                printf("Enter new value: ");
                scanf("%d", &value);
                change(pos, value);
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
