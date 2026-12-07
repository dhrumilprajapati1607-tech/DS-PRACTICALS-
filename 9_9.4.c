/*
 * Experiment No: 9.4
 * Subject: Data Structure (BE03000081)
 * Aim: Identify widely used applications which use Sorting technique for
 *      implementation of its important feature (E-Commerce Product Ranking
 *      by Price/Rating & Leaderboard Sorting).
 */

#include <stdio.h>
#include <string.h>

struct Product {
    char name[40];
    float price;
    float rating;
};

void swapProducts(struct Product* a, struct Product* b) {
    struct Product temp = *a;
    *a = *b;
    *b = temp;
}

// Quick Sort products by Price (Low to High) or Rating (High to Low)
int partition(struct Product arr[], int low, int high, int mode) {
    struct Product pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        int condition = (mode == 1) ? (arr[j].price <= pivot.price)
                                    : (arr[j].rating >= pivot.rating);
        if (condition) {
            i++;
            swapProducts(&arr[i], &arr[j]);
        }
    }
    swapProducts(&arr[i + 1], &arr[high]);
    return i + 1;
}

void sortProducts(struct Product arr[], int low, int high, int mode) {
    if (low < high) {
        int pi = partition(arr, low, high, mode);
        sortProducts(arr, low, pi - 1, mode);
        sortProducts(arr, pi + 1, high, mode);
    }
}

void displayProducts(struct Product arr[], int n) {
    printf("\n%-20s | %-10s | %-6s\n", "Product Name", "Price ($)", "Rating");
    printf("--------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-20s | $%-9.2f | %.1f / 5.0\n",
               arr[i].name, arr[i].price, arr[i].rating);
    }
}

int main() {
    struct Product catalog[] = {
        {"Wireless Mouse",     24.99, 4.3},
        {"Mechanical Keyboard",79.50, 4.8},
        {"USB-C Hub",          34.00, 4.1},
        {"27-inch Monitor",   229.99, 4.7},
        {"Laptop Stand",       19.99, 4.5}
    };
    int n = sizeof(catalog) / sizeof(catalog[0]);
    int choice;

    printf("--- E-Commerce Product Catalog Sorting (Quick Sort Application) ---\n");
    displayProducts(catalog, n);

    printf("\nSort Catalog By:\n");
    printf("1. Price: Low to High\n");
    printf("2. Customer Rating: High to Low\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    if (choice == 1 || choice == 2) {
        sortProducts(catalog, 0, n - 1, choice);
        printf("\nSorted Product Catalog:\n");
        displayProducts(catalog, n);
    } else {
        printf("Invalid choice!\n");
    }

    return 0;
}
