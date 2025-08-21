//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 100
#define MAX_STUDENTS 50
#define SUBJECTS 3

typedef struct {
    int id;
    char name[MAX_LINE_LENGTH];
    float marks[SUBJECTS];
} Student;

void readStudentRecords(FILE *file, Student students[], int *numStudents) {
    char line[MAX_LINE_LENGTH];
    int id;
    int i = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        sscanf(line, "%d%s%f%f%f%s", &id, students[i].name, &(students[i].marks[0]), &(students[i].marks[1]), &(students[i].marks[2]), "\n");
        (*numStudents)++;
        i++;
    }
}

void printStudentRecords(Student students[], int numStudents) {
    for (int i = 0; i < numStudents; i++) {
        printf("\nStudent ID: %d", students[i].id);
        printf("\nName: %s", students[i].name);
        printf("\nSubject 1 Mark: %.2f", students[i].marks[0]);
        printf("\nSubject 2 Mark: %.2f", students[i].marks[1]);
        printf("\nSubject 3 Mark: %.2f", students[i].marks[2]);
    }
}

int main() {
    FILE *file;
    Student students[MAX_STUDENTS];
    int numStudents = 0;

    file = fopen("students.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    readStudentRecords(file, students, &numStudents);
    fclose(file);

    printStudentRecords(students, numStudents);

    return 0;
}