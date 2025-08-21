//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 30
#define MAX_STUDENTS 5

typedef struct Student {
    int id;
    char name[MAX_NAME_LENGTH];
    float grades[3];
    float average;
} Student;

typedef struct StudentList {
    Student students[MAX_STUDENTS];
    int count;
} StudentList;

void initStudentList(StudentList *list) {
    list->count = 0;
}

void addStudent(StudentList *list, int id, const char *name, float g1, float g2, float g3) {
    if (list->count < MAX_STUDENTS) {
        Student *s = &list->students[list->count];
        s->id = id;
        strcpy(s->name, name);
        s->grades[0] = g1;
        s->grades[1] = g2;
        s->grades[2] = g3;
        s->average = (g1 + g2 + g3) / 3;
        list->count++;
    } else {
        printf("Student list is full.\n");
    }
}

void displayStudents(const StudentList *list) {
    printf("\n--- Student List ---\n");
    printf("ID\tName\t\tGrades\t\tAverage\n");
    printf("---------------------------------------------\n");
    
    for (int i = 0; i < list->count; i++) {
        const Student *s = &list->students[i];
        printf("%d\t%-15s\t%.2f %.2f %.2f\t%.2f\n", 
               s->id, s->name, 
               s->grades[0], s->grades[1], s->grades[2], 
               s->average);
    }
}

void visualizeGrades(const StudentList *list) {
    printf("\n--- Grades Visualization ---\n");
    
    for (int i = 0; i < list->count; i++) {
        const Student *s = &list->students[i];
        printf("%s: ", s->name);
        
        for (int j = 0; j < 3; j++) {
            int bars = (int)(s->grades[j] / 10); // Scale grades to bar length
            for (int k = 0; k < bars; k++) {
                printf("#");
            }
            printf(" (%.1f) ", s->grades[j]); // Show grade next to bars
        }
        
        printf("\n");
    }
}

int main() {
    StudentList list;
    initStudentList(&list);

    addStudent(&list, 1, "Alice", 88, 92, 84);
    addStudent(&list, 2, "Bob", 70, 75, 72);
    addStudent(&list, 3, "Charlie", 95, 91, 89);
    addStudent(&list, 4, "Diana", 75, 80, 82);
    addStudent(&list, 5, "Edward", 60, 70, 65);

    displayStudents(&list);
    visualizeGrades(&list);

    return 0;
}