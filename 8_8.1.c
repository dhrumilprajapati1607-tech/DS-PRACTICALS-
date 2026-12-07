/*
 * Experiment No: 8.1
 * Subject: Data Structure (BE03000081)
 * Aim: Write a program to implement Linear Search.
 */

#include <stdio.h>

// Linear Search function
int linearSearch(int arr[], int n, int key) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == key) {
            return i; // Return 0-based index if found
        }
    }
    return -1; // Return -1 if not found
}

int main() {
    int n, key;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid array size!\n");
        return 1;
    }

    int arr[n];
    printf("Enter %d elements:\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Enter element to search: ");
    scanf("%d", &key);

    int result = linearSearch(arr, n, key);

    if (result != -1) {
        printf("Element %d found at index %d (position %d).\n", key, result, result + 1);
    } else {
        printf("Element %d not found in the array.\n", key);
    }

    return 0;
}
