#include <stdio.h>
#include "analysis.h"

void showClassAnalysis(const Student students[], int count) {
    int i, j, topper = 0;
    float subjectTotals[SUBJECTS] = {0.0f};

    if (count == 0) {
        printf("Add student records before running class analysis.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        if (students[i].average > students[topper].average) topper = i;
        for (j = 0; j < SUBJECTS; j++)
            subjectTotals[j] += students[i].marks[j];
    }

    printf("\n=========== CLASS PERFORMANCE ANALYSIS ===========\n");
    printf("Number of students : %d\n", count);
    printf("Top performer      : %s (ID: %s)\n",
           students[topper].name, students[topper].id);
    printf("Top average        : %.2f%%\n", students[topper].average);
    printf("\nSubject-wise class averages:\n");

    for (j = 0; j < SUBJECTS; j++)
        printf("%-20s : %.2f%%\n", SUBJECT_NAMES[j], subjectTotals[j] / count);

    printf("===================================================\n");
}
