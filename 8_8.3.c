/*
 * Experiment No: 8.3
 * Subject: Data Structure (BE03000081)
 * Aim: Identify widely used applications which use Searching technique for
 *      implementation of its important feature (Phonebook / Contact Lookup &
 *      Dictionary Word Search using Binary Search).
 */

#include <stdio.h>
#include <string.h>

struct Contact {
    char name[50];
    char phone[20];
};

// Binary Search on sorted Contact Directory by Name
int searchContact(struct Contact contacts[], int n, const char* targetName) {
    int low = 0, high = n - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        int cmp = strcmp(contacts[mid].name, targetName);

        if (cmp == 0) {
            return mid;
        } else if (cmp < 0) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return -1;
}

int main() {
    // Pre-sorted contact directory (alphabetical order)
    struct Contact directory[] = {
        {"Aarav",  "+91-9876500001"},
        {"Bhavya", "+91-9876500002"},
        {"Chirag", "+91-9876500003"},
        {"Diya",   "+91-9876500004"},
        {"Eshan",  "+91-9876500005"},
        {"Fatima", "+91-9876500006"}
    };
    int n = sizeof(directory) / sizeof(directory[0]);
    char query[50];

    printf("--- Phonebook Contact Lookup (Binary Search Application) ---\n");
    printf("Available Contacts:\n");
    for (int i = 0; i < n; i++) {
        printf("  %d. %s\n", i + 1, directory[i].name);
    }

    printf("\nEnter contact name to search: ");
    scanf("%s", query);

    int idx = searchContact(directory, n, query);

    if (idx != -1) {
        printf("Contact Found -> Name: %s | Phone: %s\n",
               directory[idx].name, directory[idx].phone);
    } else {
        printf("Contact '%s' not found in directory.\n", query);
    }

    return 0;
}
