/*
 * Experiment No: 0.2
 * Subject: Data Structure (BE03000081)
 * Aim: Write a program to perform addition, subtraction, and multiplication
 *      of matrices using arrays.
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX 10

void inputMatrix(int mat[MAX][MAX], int rows, int cols, const char *name) {
    printf("Enter elements of Matrix %s (%d x %d):\n", name, rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%s[%d][%d] = ", name, i, j);
            scanf("%d", &mat[i][j]);
        }
    }
}

void displayMatrix(int mat[MAX][MAX], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%5d ", mat[i][j]);
        }
        printf("\n");
    }
}

void addMatrices(int A[MAX][MAX], int B[MAX][MAX], int C[MAX][MAX], int r, int c) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            C[i][j] = A[i][j] + B[i][j];
        }
    }
}

void subtractMatrices(int A[MAX][MAX], int B[MAX][MAX], int C[MAX][MAX], int r, int c) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            C[i][j] = A[i][j] - B[i][j];
        }
    }
}

void multiplyMatrices(int A[MAX][MAX], int B[MAX][MAX], int C[MAX][MAX], int r1, int c1, int c2) {
    for (int i = 0; i < r1; i++) {
        for (int j = 0; j < c2; j++) {
            C[i][j] = 0;
            for (int k = 0; k < c1; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

int main() {
    int A[MAX][MAX], B[MAX][MAX], C[MAX][MAX];
    int r1, c1, r2, c2, choice;

    printf("Enter rows and columns for Matrix A (max %d): ", MAX);
    scanf("%d %d", &r1, &c1);
    printf("Enter rows and columns for Matrix B (max %d): ", MAX);
    scanf("%d %d", &r2, &c2);

    if (r1 <= 0 || c1 <= 0 || r2 <= 0 || c2 <= 0 ||
        r1 > MAX || c1 > MAX || r2 > MAX || c2 > MAX) {
        printf("Invalid matrix dimensions!\n");
        return 1;
    }

    inputMatrix(A, r1, c1, "A");
    inputMatrix(B, r2, c2, "B");

    while (1) {
        printf("\n--- Matrix Operations Menu ---\n");
        printf("1. Addition (A + B)\n");
        printf("2. Subtraction (A - B)\n");
        printf("3. Multiplication (A x B)\n");
        printf("4. Display Matrices A and B\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (r1 == r2 && c1 == c2) {
                    addMatrices(A, B, C, r1, c1);
                    printf("\nResult of Addition (A + B):\n");
                    displayMatrix(C, r1, c1);
                } else {
                    printf("Addition not possible! Matrices A and B must have the same dimensions.\n");
                }
                break;
            case 2:
                if (r1 == r2 && c1 == c2) {
                    subtractMatrices(A, B, C, r1, c1);
                    printf("\nResult of Subtraction (A - B):\n");
                    displayMatrix(C, r1, c1);
                } else {
                    printf("Subtraction not possible! Matrices A and B must have the same dimensions.\n");
                }
                break;
            case 3:
                if (c1 == r2) {
                    multiplyMatrices(A, B, C, r1, c1, c2);
                    printf("\nResult of Multiplication (A x B) [%d x %d]:\n", r1, c2);
                    displayMatrix(C, r1, c2);
                } else {
                    printf("Multiplication not possible! Columns of A (%d) must equal rows of B (%d).\n", c1, r2);
                }
                break;
            case 4:
                printf("\nMatrix A:\n");
                displayMatrix(A, r1, c1);
                printf("\nMatrix B:\n");
                displayMatrix(B, r2, c2);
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
