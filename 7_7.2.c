/*
 * Experiment No: 7.2
 * Subject: Data Structure (BE03000081)
 * Aim: Identify widely used applications which use Graph data structure for
 *      implementation of its important feature (Social Network Friend
 *      Recommendations & Shortest Path Navigation using BFS).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 10

char users[MAX_USERS][30] = {
    "Alice", "Bob", "Charlie", "David", "Eve", "Frank"
};

int network[MAX_USERS][MAX_USERS];
int numUsers = 6;

void addFriendship(int u, int v) {
    network[u][v] = 1;
    network[v][u] = 1;
}

// Find shortest connection path & mutual friend suggestions using BFS
void analyzeSocialNetwork(int startUser) {
    int visited[MAX_USERS] = {0};
    int distance[MAX_USERS];
    int parent[MAX_USERS];
    int queue[MAX_USERS];
    int front = 0, rear = 0;

    for (int i = 0; i < numUsers; i++) {
        distance[i] = -1;
        parent[i] = -1;
    }

    visited[startUser] = 1;
    distance[startUser] = 0;
    queue[rear++] = startUser;

    while (front < rear) {
        int curr = queue[front++];
        for (int i = 0; i < numUsers; i++) {
            if (network[curr][i] == 1 && !visited[i]) {
                visited[i] = 1;
                distance[i] = distance[curr] + 1;
                parent[i] = curr;
                queue[rear++] = i;
            }
        }
    }

    printf("\n--- Social Network Analysis for %s (Graph BFS Application) ---\n", users[startUser]);

    printf("\n1. Direct Friends (Distance = 1):\n");
    for (int i = 0; i < numUsers; i++) {
        if (distance[i] == 1) {
            printf("   - %s\n", users[i]);
        }
    }

    printf("\n2. Friend Recommendations / Mutual Connections (Distance = 2):\n");
    int foundRec = 0;
    for (int i = 0; i < numUsers; i++) {
        if (distance[i] == 2) {
            printf("   - %s (connected via %s)\n", users[i], users[parent[i]]);
            foundRec = 1;
        }
    }
    if (!foundRec) {
        printf("   - None\n");
    }

    printf("\n3. Degrees of Separation from %s:\n", users[startUser]);
    for (int i = 0; i < numUsers; i++) {
        if (i != startUser) {
            if (distance[i] != -1) {
                printf("   - To %-8s: %d hop(s)\n", users[i], distance[i]);
            } else {
                printf("   - To %-8s: Not connected\n", users[i]);
            }
        }
    }
}

int main() {
    for (int i = 0; i < numUsers; i++) {
        for (int j = 0; j < numUsers; j++) {
            network[i][j] = 0;
        }
    }

    // Build sample social graph
    addFriendship(0, 1); // Alice - Bob
    addFriendship(0, 2); // Alice - Charlie
    addFriendship(1, 3); // Bob - David
    addFriendship(2, 4); // Charlie - Eve
    addFriendship(3, 5); // David - Frank

    int choice;
    printf("Users in Social Network:\n");
    for (int i = 0; i < numUsers; i++) {
        printf("%d. %s\n", i, users[i]);
    }

    printf("\nSelect user ID (0 to %d) to view friend recommendations: ", numUsers - 1);
    scanf("%d", &choice);

    if (choice >= 0 && choice < numUsers) {
        analyzeSocialNetwork(choice);
    } else {
        printf("Invalid user ID!\n");
    }

    return 0;
}
