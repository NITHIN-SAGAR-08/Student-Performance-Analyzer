#include "calculations.h"

char findGrade(float average) {
    if (average >= 90.0f) return 'A';
    if (average >= 75.0f) return 'B';
    if (average >= 60.0f) return 'C';
    if (average >= 40.0f) return 'D';
    return 'F';
}

void calculateResult(Student *student) {
    int i;
    student->total = 0;
    for (i = 0; i < SUBJECTS; i++)
        student->total += student->marks[i];

    student->average = (float)student->total / SUBJECTS;
    student->grade = findGrade(student->average);
}
