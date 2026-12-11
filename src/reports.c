#include <stdio.h>
#include "reports.h"

void displayStudent(const Student *student) {
    int i;
    int improvementFound = 0;

    printf("\n--------------- STUDENT REPORT ---------------\n");
    printf("Student ID : %s\n", student->id);
    printf("Name       : %s\n", student->name);
    printf("-----------------------------------------------\n");

    for (i = 0; i < SUBJECTS; i++)
        printf("%-20s : %3d / 100\n", SUBJECT_NAMES[i], student->marks[i]);

    printf("-----------------------------------------------\n");
    printf("Total      : %d / %d\n", student->total, SUBJECTS * 100);
    printf("Average    : %.2f%%\n", student->average);
    printf("Grade      : %c\n", student->grade);
    printf("Status     : %s\n",
           student->average < 40.0f ? "Needs academic support" : "Pass-level overall average");

    printf("\nImprovement suggestions:\n");
    for (i = 0; i < SUBJECTS; i++) {
        if (student->marks[i] < 40) {
            printf("- %s: revise the fundamentals and seek help from your teacher.\n",
                   SUBJECT_NAMES[i]);
            improvementFound = 1;
        } else if (student->marks[i] < 60) {
            printf("- %s: practise more questions every week and review mistakes.\n",
                   SUBJECT_NAMES[i]);
            improvementFound = 1;
        }
    }

    if (!improvementFound) {
        printf("- Maintain your current study routine.\n");
        printf("- Try advanced questions to strengthen your understanding.\n");
    }
    printf("------------------------------------------------\n");
}

void displayAll(const Student students[], int count) {
    int i;
    if (count == 0) {
        printf("No student records are available. Add a record first.\n");
        return;
    }
    for (i = 0; i < count; i++) displayStudent(&students[i]);
}
