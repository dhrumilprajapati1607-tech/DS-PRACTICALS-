/*
 * Experiment No: 6.3
 * Subject: Data Structure (BE03000081)
 * Aim: Identify widely used applications which use Tree data structure for
 *      implementation of its important feature (Hierarchical File System &
 *      Database/Dictionary Indexing via BST).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct DirectoryEntry {
    char name[50];
    char type[10]; // "FILE" or "FOLDER"
    struct DirectoryEntry* left;
    struct DirectoryEntry* right;
};

struct DirectoryEntry* createEntry(const char* name, const char* type) {
    struct DirectoryEntry* node = (struct DirectoryEntry*)malloc(sizeof(struct DirectoryEntry));
    if (node == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    strcpy(node->name, name);
    strcpy(node->type, type);
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Insert entry alphabetically into the File System Index (BST)
struct DirectoryEntry* insertEntry(struct DirectoryEntry* root, const char* name, const char* type) {
    if (root == NULL) {
        return createEntry(name, type);
    }
    int cmp = strcmp(name, root->name);
    if (cmp < 0) {
        root->left = insertEntry(root->left, name, type);
    } else if (cmp > 0) {
        root->right = insertEntry(root->right, name, type);
    }
    return root;
}

// Fast O(log n) lookup of files/folders using BST property
struct DirectoryEntry* searchEntry(struct DirectoryEntry* root, const char* name) {
    if (root == NULL) {
        return NULL;
    }
    int cmp = strcmp(name, root->name);
    if (cmp == 0) {
        return root;
    } else if (cmp < 0) {
        return searchEntry(root->left, name);
    } else {
        return searchEntry(root->right, name);
    }
}

// In-order traversal produces sorted directory listing
void listSortedDirectory(struct DirectoryEntry* root) {
    if (root != NULL) {
        listSortedDirectory(root->left);
        printf("  [%-6s] %s\n", root->type, root->name);
        listSortedDirectory(root->right);
    }
}

int main() {
    struct DirectoryEntry* fsRoot = NULL;
    int choice;
    char name[50], type[10];

    // Pre-populate sample file system entries
    fsRoot = insertEntry(fsRoot, "Documents", "FOLDER");
    fsRoot = insertEntry(fsRoot, "Applications", "FOLDER");
    fsRoot = insertEntry(fsRoot, "System", "FOLDER");
    fsRoot = insertEntry(fsRoot, "README.md", "FILE");
    fsRoot = insertEntry(fsRoot, "main.c", "FILE");

    while (1) {
        printf("\n--- File System Directory Index (BST Application) ---\n");
        printf("1. Add File/Folder Entry\n");
        printf("2. Search File/Folder\n");
        printf("3. List Sorted Directory (In-order Traversal)\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter type (FILE/FOLDER): ");
                scanf("%s", type);
                fsRoot = insertEntry(fsRoot, name, type);
                printf("Added '%s' to index.\n", name);
                break;
            case 2:
                printf("Enter name to search: ");
                scanf("%s", name);
                struct DirectoryEntry* found = searchEntry(fsRoot, name);
                if (found != NULL) {
                    printf("Found: [%s] %s\n", found->type, found->name);
                } else {
                    printf("Entry '%s' not found.\n", name);
                }
                break;
            case 3:
                printf("\nSorted Directory Listing:\n");
                listSortedDirectory(fsRoot);
                break;
            case 4:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
