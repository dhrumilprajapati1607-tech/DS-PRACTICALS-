/*
 * Experiment No: 7.1
 * Subject: Data Structure (BE03000081)
 * Aim: Write a program to perform BFS and DFS on a given graph.
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX 20

int adj[MAX][MAX];
int visited[MAX];
int queue[MAX];
int front = -1, rear = -1;
int n;

// Reset visited array before each traversal
void resetVisited() {
    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }
}

// Queue helper functions for BFS
void enqueue(int vertex) {
    if (rear == MAX - 1) {
        return;
    }
    if (front == -1) {
        front = 0;
    }
    queue[++rear] = vertex;
}

int dequeue() {
    if (front == -1 || front > rear) {
        return -1;
    }
    return queue[front++];
}

int isQueueEmpty() {
    return (front == -1 || front > rear);
}

// Breadth First Search (BFS)
void BFS(int startVertex) {
    resetVisited();
    front = rear = -1;

    visited[startVertex] = 1;
    enqueue(startVertex);

    printf("BFS Traversal starting from vertex %d: ", startVertex);

    while (!isQueueEmpty()) {
        int current = dequeue();
        printf("%d ", current);

        for (int i = 0; i < n; i++) {
            if (adj[current][i] == 1 && !visited[i]) {
                visited[i] = 1;
                enqueue(i);
            }
        }
    }
    printf("\n");
}

// Recursive helper for Depth First Search (DFS)
void DFSUtil(int vertex) {
    visited[vertex] = 1;
    printf("%d ", vertex);

    for (int i = 0; i < n; i++) {
        if (adj[vertex][i] == 1 && !visited[i]) {
            DFSUtil(i);
        }
    }
}

// Depth First Search (DFS)
void DFS(int startVertex) {
    resetVisited();
    printf("DFS Traversal starting from vertex %d: ", startVertex);
    DFSUtil(startVertex);
    printf("\n");
}

// Display Adjacency Matrix
void displayGraph() {
    printf("\nAdjacency Matrix:\n   ");
    for (int i = 0; i < n; i++) {
        printf("%d ", i);
    }
    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("%d: ", i);
        for (int j = 0; j < n; j++) {
            printf("%d ", adj[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int edges, u, v, choice, start, isDirected;

    printf("Enter number of vertices (max %d): ", MAX);
    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid number of vertices!\n");
        return 1;
    }

    // Initialize adjacency matrix to 0
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            adj[i][j] = 0;
        }
    }

    printf("Is the graph directed? (1 for Yes, 0 for No): ");
    scanf("%d", &isDirected);

    printf("Enter number of edges: ");
    scanf("%d", &edges);

    printf("Enter edges (u v) using 0-based vertex indices (0 to %d):\n", n - 1);
    for (int i = 0; i < edges; i++) {
        printf("Edge %d: ", i + 1);
        scanf("%d %d", &u, &v);
        if (u >= 0 && u < n && v >= 0 && v < n) {
            adj[u][v] = 1;
            if (!isDirected) {
                adj[v][u] = 1;
            }
        } else {
            printf("Invalid edge (%d, %d)! Re-enter.\n", u, v);
            i--;
        }
    }

    while (1) {
        printf("\n--- Graph Traversal Menu ---\n");
        printf("1. Breadth First Search (BFS)\n");
        printf("2. Depth First Search (DFS)\n");
        printf("3. Display Adjacency Matrix\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter starting vertex (0 to %d): ", n - 1);
                scanf("%d", &start);
                if (start >= 0 && start < n) {
                    BFS(start);
                } else {
                    printf("Invalid vertex!\n");
                }
                break;
            case 2:
                printf("Enter starting vertex (0 to %d): ", n - 1);
                scanf("%d", &start);
                if (start >= 0 && start < n) {
                    DFS(start);
                } else {
                    printf("Invalid vertex!\n");
                }
                break;
            case 3:
                displayGraph();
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
