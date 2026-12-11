#ifndef STUDENT_H
#define STUDENT_H

#define MAX_STUDENTS 50
#define SUBJECTS 5
#define NAME_LENGTH 50
#define ID_LENGTH 20

typedef struct {
    char id[ID_LENGTH];
    char name[NAME_LENGTH];
    int marks[SUBJECTS];
    int total;
    float average;
    char grade;
} Student;

extern const char SUBJECT_NAMES[SUBJECTS][24];

void addStudent(Student students[], int *count);
int findStudentById(const Student students[], int count, const char id[]);

#endif
