/*
 * Experiment No: 10.2
 * Subject: Data Structure (BE03000081)
 * Aim: Write a program to demonstrate the file primitives such as
 *      fopen, fclose, fprintf (along with fscanf / fgets for reading).
 */

#include <stdio.h>
#include <stdlib.h>

struct Student {
    int rollNo;
    char name[50];
    float marks;
};

int main() {
    FILE *fp;
    const char *filename = "students.txt";
    int n;
    struct Student s;

    // 1. Writing records to a file using fopen("w"), fprintf, and fclose
    fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error opening file for writing!\n");
        return 1;
    }

    printf("Enter number of student records to write: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\nEnter details for Student %d:\n", i + 1);
        printf("Roll No : ");
        scanf("%d", &s.rollNo);
        printf("Name    : ");
        scanf("%s", s.name);
        printf("Marks   : ");
        scanf("%f", &s.marks);

        // Write formatted record using fprintf
        fprintf(fp, "%d %s %.2f\n", s.rollNo, s.name, s.marks);
    }

    fclose(fp);
    printf("\nRecords successfully written and file closed using fclose().\n");

    // 2. Appending a footer note using fopen("a") and fprintf
    fp = fopen(filename, "a");
    if (fp != NULL) {
        fprintf(fp, "--- End of Student Records ---\n");
        fclose(fp);
    }

    // 3. Reading records back from the file using fopen("r"), fgets, and fclose
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file for reading!\n");
        return 1;
    }

    printf("\n--- Reading Contents from '%s' ---\n", filename);
    char line[128];
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);
    }

    fclose(fp);
    return 0;
}
