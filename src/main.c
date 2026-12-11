#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"
#include "reports.h"
#include "analysis.h"

static int readMenuChoice(void) {
    char line[64];
    char *end;
    long value;

    while (1) {
        printf("Enter your choice: ");
        if (fgets(line, sizeof line, stdin) == NULL) return 5;
        value = strtol(line, &end, 10);
        while (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r') end++;
        if (end != line && *end == '\0' && value >= 1 && value <= 5)
            return (int)value;
        printf("Invalid choice. Please enter a number from 1 to 5.\n");
    }
}

int main(void) {
    Student students[MAX_STUDENTS];
    int count = 0;
    int choice;

    do {
        printf("\n========================================\n");
        printf("       STUDENT PERFORMANCE ANALYZER\n");
        printf("========================================\n");
        printf("1. Add student record\n");
        printf("2. Display all student records\n");
        printf("3. Search student by ID\n");
        printf("4. Class performance analysis\n");
        printf("5. Exit\n");

        choice = readMenuChoice();

        switch (choice) {
            case 1:
                addStudent(students, &count);
                break;
            case 2:
                displayAll(students, count);
                break;
            case 3: {
                char id[ID_LENGTH];
                int index;
                printf("Enter student ID to search: ");
                if (fgets(id, sizeof id, stdin) == NULL) break;
                id[strcspn(id, "\r\n")] = '\0';
                index = findStudentById(students, count, id);
                if (index >= 0) displayStudent(&students[index]);
                else printf("No record found for ID '%s'.\n", id);
                break;
            }
            case 4:
                showClassAnalysis(students, count);
                break;
            case 5:
                printf("Thank you for using Student Performance Analyzer.\n");
                break;
        }
    } while (choice != 5);

    return 0;
}
