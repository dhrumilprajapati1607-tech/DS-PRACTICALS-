/*
 * Experiment No: 8.2
 * Subject: Data Structure (BE03000081)
 * Aim: Write a program to implement Binary Search.
 */

#include <stdio.h>

// Iterative Binary Search function (requires sorted array)
int binarySearch(int arr[], int n, int key) {
    int low = 0, high = n - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] == key) {
            return mid; // Element found at mid
        } else if (arr[mid] < key) {
            low = mid + 1; // Search in the right half
        } else {
            high = mid - 1; // Search in the left half
        }
    }

    return -1; // Element not found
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
    printf("Enter %d elements in ascending (sorted) order:\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Enter element to search: ");
    scanf("%d", &key);

    int result = binarySearch(arr, n, key);

    if (result != -1) {
        printf("Element %d found at index %d (position %d).\n", key, result, result + 1);
    } else {
        printf("Element %d not found in the array.\n", key);
    }

    return 0;
}
