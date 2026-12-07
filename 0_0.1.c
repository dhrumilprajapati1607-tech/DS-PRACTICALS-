/*
 * Experiment No: 0.1
 * Subject: Data Structure (BE03000081)
 * Aim: Write a program that demonstrates the concept of Call by Value and Call by Reference.
 */

#include <stdio.h>

// Call by Value: receives copies of values; changes do not affect caller variables
void swapByValue(int a, int b) {
    int temp = a;
    a = b;
    b = temp;
    printf("Inside swapByValue -> a = %d, b = %d (local copies swapped)\n", a, b);
}

// Call by Reference (via pointers in C): receives addresses; changes affect caller variables
void swapByReference(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
    printf("Inside swapByReference -> *a = %d, *b = %d (original values swapped)\n", *a, *b);
}

int main() {
    int x, y;

    printf("Enter two integers (x and y): ");
    scanf("%d %d", &x, &y);

    printf("\nInitial values in main -> x = %d, y = %d\n", x, y);

    // 1. Demonstrate Call by Value
    swapByValue(x, y);
    printf("After swapByValue in main -> x = %d, y = %d (unchanged)\n", x, y);

    // 2. Demonstrate Call by Reference
    swapByReference(&x, &y);
    printf("After swapByReference in main -> x = %d, y = %d (updated)\n", x, y);

    return 0;
}
