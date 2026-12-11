#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"
#include "calculations.h"

const char SUBJECT_NAMES[SUBJECTS][24] = {
    "Mathematics",
    "Physics",
    "Basic Electrical",
    "Electronics",
    "C Programming"
};

static void readLine(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    buffer[strcspn(buffer, "\r\n")] = '\0';
}

static int readIntegerInRange(const char *prompt, int min, int max) {
    char line[100];
    char *end;
    long value;

    while (1) {
        readLine(prompt, line, sizeof line);
        value = strtol(line, &end, 10);
        while (*end == ' ' || *end == '\t') end++;
        if (end != line && (*end == '\0') && value >= min && value <= max)
            return (int)value;
        printf("Please enter a valid number between %d and %d.\n", min, max);
    }
}

int findStudentById(const Student students[], int count, const char id[]) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(students[i].id, id) == 0) return i;
    }
    return -1;
}

void addStudent(Student students[], int *count) {
    Student *current;
    char prompt[100];
    int i;

    if (*count >= MAX_STUDENTS) {
        printf("Storage is full. Maximum capacity is %d students.\n", MAX_STUDENTS);
        return;
    }

    current = &students[*count];

    while (1) {
        readLine("Enter student ID: ", current->id, sizeof current->id);
        if (current->id[0] == '\0') {
            printf("Student ID cannot be empty.\n");
        } else if (findStudentById(students, *count, current->id) >= 0) {
            printf("That student ID already exists. Enter a unique ID.\n");
        } else {
            break;
        }
    }

    do {
        readLine("Enter student name: ", current->name, sizeof current->name);
        if (current->name[0] == '\0') printf("Student name cannot be empty.\n");
    } while (current->name[0] == '\0');

    for (i = 0; i < SUBJECTS; i++) {
        snprintf(prompt, sizeof prompt, "Enter marks in %s (0-100): ", SUBJECT_NAMES[i]);
        current->marks[i] = readIntegerInRange(prompt, 0, 100);
    }

    calculateResult(current);
    (*count)++;
    printf("Student record added successfully.\n");
}
