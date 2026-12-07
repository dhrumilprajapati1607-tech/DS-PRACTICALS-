/*
 * Experiment No: 5.2
 * Subject: Data Structure (BE03000081)
 * Aim: Identify widely used application which uses circular linked list for
 *      implementation of its important feature (CPU Round-Robin Scheduling).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Process {
    char name[10];
    int burstTime;
    struct Process* next;
};

struct Process* head = NULL;

// Add process to the circular ready queue
void addProcess(const char* name, int burstTime) {
    struct Process* newProc = (struct Process*)malloc(sizeof(struct Process));
    if (newProc == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    strcpy(newProc->name, name);
    newProc->burstTime = burstTime;

    if (head == NULL) {
        head = newProc;
        newProc->next = head;
    } else {
        struct Process* temp = head;
        while (temp->next != head) {
            temp = temp->next;
        }
        temp->next = newProc;
        newProc->next = head;
    }
}

// Simulate CPU Round-Robin Time-Sharing Scheduling using Circular Linked List
void simulateRoundRobin(int timeQuantum) {
    if (head == NULL) {
        printf("No processes in the ready queue.\n");
        return;
    }

    printf("\n--- OS CPU Round-Robin Scheduling (Time Quantum = %d ms) ---\n", timeQuantum);
    struct Process* curr = head;
    struct Process* prev = head;

    // Position prev at the last node
    while (prev->next != head) {
        prev = prev->next;
    }

    int totalTime = 0;

    while (head != NULL) {
        int execTime = (curr->burstTime > timeQuantum) ? timeQuantum : curr->burstTime;
        curr->burstTime -= execTime;
        totalTime += execTime;

        printf("[t = %2d ms] Executed %-4s for %d ms | Remaining Burst: %d ms\n",
               totalTime, curr->name, execTime, curr->burstTime);

        if (curr->burstTime == 0) {
            printf("           -> %s completed! Removing from circular queue.\n", curr->name);
            if (curr == head && curr->next == head) {
                free(curr);
                head = NULL;
                break;
            } else {
                if (curr == head) {
                    head = head->next;
                }
                prev->next = curr->next;
                struct Process* toFree = curr;
                curr = curr->next;
                free(toFree);
            }
        } else {
            prev = curr;
            curr = curr->next;
        }
    }

    printf("\nAll processes completed in %d ms.\n", totalTime);
}

int main() {
    int n, burst, quantum;
    char name[10];

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (int i = 1; i <= n; i++) {
        sprintf(name, "P%d", i);
        printf("Enter burst time (ms) for %s: ", name);
        scanf("%d", &burst);
        addProcess(name, burst);
    }

    printf("Enter CPU Time Quantum (ms): ");
    scanf("%d", &quantum);

    simulateRoundRobin(quantum);

    return 0;
}
