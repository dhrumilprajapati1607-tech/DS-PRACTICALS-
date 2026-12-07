/*
 * Experiment No: 6.2
 * Subject: Data Structure (BE03000081)
 * Aim: Implement recursive tree traversing methods:
 *      in-order, pre-order, and post-order traversal.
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

// Insert a node into the BST
struct Node* insert(struct Node* root, int key) {
    if (root == NULL) {
        return createNode(key);
    }
    if (key < root->key) {
        root->left = insert(root->left, key);
    } else if (key > root->key) {
        root->right = insert(root->right, key);
    }
    return root;
}

// Recursive Pre-order Traversal: Root -> Left -> Right
void preOrder(struct Node* root) {
    if (root != NULL) {
        printf("%d ", root->key);
        preOrder(root->left);
        preOrder(root->right);
    }
}

// Recursive In-order Traversal: Left -> Root -> Right
void inOrder(struct Node* root) {
    if (root != NULL) {
        inOrder(root->left);
        printf("%d ", root->key);
        inOrder(root->right);
    }
}

// Recursive Post-order Traversal: Left -> Right -> Root
void postOrder(struct Node* root) {
    if (root != NULL) {
        postOrder(root->left);
        postOrder(root->right);
        printf("%d ", root->key);
    }
}

int main() {
    struct Node* root = NULL;
    int choice, n, key;

    while (1) {
        printf("\n--- Recursive Tree Traversals ---\n");
        printf("1. Insert Nodes into BST\n");
        printf("2. Pre-order Traversal (Root -> Left -> Right)\n");
        printf("3. In-order Traversal (Left -> Root -> Right)\n");
        printf("4. Post-order Traversal (Left -> Right -> Root)\n");
        printf("5. Display All Traversals\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter number of nodes: ");
                scanf("%d", &n);
                for (int i = 0; i < n; i++) {
                    printf("Enter key %d: ", i + 1);
                    scanf("%d", &key);
                    root = insert(root, key);
                }
                break;
            case 2:
                printf("Pre-order Traversal: ");
                preOrder(root);
                printf("\n");
                break;
            case 3:
                printf("In-order Traversal: ");
                inOrder(root);
                printf("\n");
                break;
            case 4:
                printf("Post-order Traversal: ");
                postOrder(root);
                printf("\n");
                break;
            case 5:
                printf("Pre-order  : ");
                preOrder(root);
                printf("\nIn-order   : ");
                inOrder(root);
                printf("\nPost-order : ");
                postOrder(root);
                printf("\n");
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
