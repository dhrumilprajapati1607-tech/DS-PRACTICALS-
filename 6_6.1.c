/*
 * Experiment No: 6.1
 * Subject: Data Structure (BE03000081)
 * Aim: Write a program which creates a Binary Search Tree (BST).
 */

#include <stdio.h>
#include <stdlib.h>

struct Node {
    int key;
    struct Node* left;
    struct Node* right;
};

// Create a new BST node
struct Node* createNode(int key) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->key = key;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Insert a key into the Binary Search Tree
struct Node* insert(struct Node* root, int key) {
    if (root == NULL) {
        return createNode(key);
    }

    if (key < root->key) {
        root->left = insert(root->left, key);
    } else if (key > root->key) {
        root->right = insert(root->right, key);
    } else {
        printf("Duplicate key %d ignored.\n", key);
    }

    return root;
}

// Search for a key in the BST
struct Node* search(struct Node* root, int key) {
    if (root == NULL || root->key == key) {
        return root;
    }
    if (key < root->key) {
        return search(root->left, key);
    }
    return search(root->right, key);
}

// Display BST structure (sideways tree view)
void displayTree(struct Node* root, int space) {
    if (root == NULL) {
        return;
    }
    space += 5;
    displayTree(root->right, space);

    printf("\n");
    for (int i = 5; i < space; i++) {
        printf(" ");
    }
    printf("%d\n", root->key);

    displayTree(root->left, space);
}

int main() {
    struct Node* root = NULL;
    int choice, n, key;

    while (1) {
        printf("\n--- Binary Search Tree (BST) Creation ---\n");
        printf("1. Create BST (Insert multiple nodes)\n");
        printf("2. Insert a single node\n");
        printf("3. Search a key\n");
        printf("4. Display Tree Structure\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter number of nodes to insert: ");
                scanf("%d", &n);
                for (int i = 0; i < n; i++) {
                    printf("Enter key %d: ", i + 1);
                    scanf("%d", &key);
                    root = insert(root, key);
                }
                printf("BST updated successfully.\n");
                break;
            case 2:
                printf("Enter key to insert: ");
                scanf("%d", &key);
                root = insert(root, key);
                printf("Inserted %d into BST.\n", key);
                break;
            case 3:
                printf("Enter key to search: ");
                scanf("%d", &key);
                if (search(root, key) != NULL) {
                    printf("Key %d found in the BST.\n", key);
                } else {
                    printf("Key %d not found in the BST.\n", key);
                }
                break;
            case 4:
                if (root == NULL) {
                    printf("BST is empty.\n");
                } else {
                    printf("\nBST Structure (Right subtree on top, Left on bottom):\n");
                    displayTree(root, 0);
                }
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
