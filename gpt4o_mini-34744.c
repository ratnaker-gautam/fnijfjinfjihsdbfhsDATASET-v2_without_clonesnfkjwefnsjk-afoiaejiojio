//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 30
#define MAX_STUDENTS 100

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    float gpa;
} Student;

typedef struct {
    Student students[MAX_STUDENTS];
    int count;
} StudentList;

// Function prototypes
void initializeStudentList(StudentList *list);
void addStudent(StudentList *list, int id, const char *name, float gpa);
void deleteStudent(StudentList *list, int id);
void displayStudents(const StudentList *list);
void visualizeStudentGPA(const StudentList *list);
void sortStudentsByGPA(StudentList *list);
void swapStudents(Student *a, Student *b);

int main() {
    StudentList studentList;
    initializeStudentList(&studentList);

    // Adding Students
    addStudent(&studentList, 1, "Alice", 3.9);
    addStudent(&studentList, 2, "Bob", 2.8);
    addStudent(&studentList, 3, "Charlie", 3.1);
    addStudent(&studentList, 4, "David", 3.5);
    addStudent(&studentList, 5, "Eve", 4.0);

    printf("Current Student List:\n");
    displayStudents(&studentList);

    printf("\nVisualizing GPA:\n");
    visualizeStudentGPA(&studentList);

    printf("\nSorting Students by GPA:\n");
    sortStudentsByGPA(&studentList);
    displayStudents(&studentList);
    
    // Deleting a student
    deleteStudent(&studentList, 2); // Remove Bob
    printf("\nUpdated Student List after deletion:\n");
    displayStudents(&studentList);

    return 0;
}

void initializeStudentList(StudentList *list) {
    list->count = 0;
}

void addStudent(StudentList *list, int id, const char *name, float gpa) {
    if (list->count < MAX_STUDENTS) {
        list->students[list->count].id = id;
        strncpy(list->students[list->count].name, name, MAX_NAME_LEN);
        list->students[list->count].gpa = gpa;
        list->count++;
    }
}

void deleteStudent(StudentList *list, int id) {
    int found = 0;
    for (int i = 0; i < list->count; i++) {
        if (list->students[i].id == id) {
            found = 1;
        }
        if (found && i < list->count - 1) {
            list->students[i] = list->students[i + 1];
        }
    }
    if (found) {
        list->count--;
    }
}

void displayStudents(const StudentList *list) {
    printf("%-5s %-30s %-6s\n", "ID", "Name", "GPA");
    printf("-------------------------------------\n");
    for (int i = 0; i < list->count; i++) {
        printf("%-5d %-30s %.2f\n", list->students[i].id, list->students[i].name, list->students[i].gpa);
    }
}

void visualizeStudentGPA(const StudentList *list) {
    for (int i = 0; i < list->count; i++) {
        printf("%-30s | ", list->students[i].name);
        int bars = (int)(list->students[i].gpa * 10);
        for (int j = 0; j < bars; j++) {
            printf("█");
        }
        for (int j = bars; j < 40; j++) {
            printf(" ");
        }
        printf(" | GPA: %.2f\n", list->students[i].gpa);
    }
}

void sortStudentsByGPA(StudentList *list) {
    for (int i = 0; i < list->count - 1; i++) {
        for (int j = 0; j < list->count - i - 1; j++) {
            if (list->students[j].gpa > list->students[j + 1].gpa) {
                swapStudents(&list->students[j], &list->students[j + 1]);
            }
        }
    }
}

void swapStudents(Student *a, Student *b) {
    Student temp = *a;
    *a = *b;
    *b = temp;
}