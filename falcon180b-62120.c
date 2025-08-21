//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_ENTRIES 100

typedef struct {
    char name[20];
    int age;
    float gpa;
} Student;

void addStudent(Student students[], int count, char name[], int age, float gpa) {
    if (count < MAX_ENTRIES) {
        strcpy(students[count].name, name);
        students[count].age = age;
        students[count].gpa = gpa;
        count++;
    } else {
        printf("Error: Maximum number of students reached.\n");
    }
}

void deleteStudent(Student students[], int count, char name[]) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(students[i].name, name) == 0) {
            strcpy(students[i].name, "");
            students[i].age = 0;
            students[i].gpa = 0;
            count--;
            break;
        }
    }
}

void printStudents(Student students[], int count) {
    int i;
    for (i = 0; i < count; i++) {
        printf("%s %d %.2f\n", students[i].name, students[i].age, students[i].gpa);
    }
}

int main() {
    Student students[MAX_ENTRIES];
    int count = 0;

    addStudent(students, count, "John Doe", 18, 3.5);
    addStudent(students, count, "Jane Smith", 19, 3.8);
    addStudent(students, count, "Jim Brown", 20, 2.7);

    printStudents(students, count);

    deleteStudent(students, count, "Jim Brown");

    printStudents(students, count);

    return 0;
}