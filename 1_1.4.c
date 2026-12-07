/*
 * Experiment No: 1.4
 * Subject: Data Structure (BE03000081)
 * Aim: Write a program to implement Tower of Hanoi problem.
 */

#include <stdio.h>

int moveCount = 0;

// Recursive function to solve Tower of Hanoi
void towerOfHanoi(int n, char source, char auxiliary, char destination) {
    if (n == 1) {
        moveCount++;
        printf("Move %2d: Move disk 1 from %c -> %c\n", moveCount, source, destination);
        return;
    }

    // Move n-1 disks from source to auxiliary using destination
    towerOfHanoi(n - 1, source, destination, auxiliary);

    // Move the nth disk from source to destination
    moveCount++;
    printf("Move %2d: Move disk %d from %c -> %c\n", moveCount, n, source, destination);

    // Move n-1 disks from auxiliary to destination using source
    towerOfHanoi(n - 1, auxiliary, source, destination);
}

int main() {
    int n;

    printf("Enter the number of disks: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Number of disks must be at least 1.\n");
        return 1;
    }

    printf("\nSequence of moves for %d disks (Source: A, Auxiliary: B, Destination: C):\n", n);
    towerOfHanoi(n, 'A', 'B', 'C');

    printf("\nTotal moves required: %d (2^%d - 1)\n", moveCount, n);

    return 0;
}
