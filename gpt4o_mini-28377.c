//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    int id;
    char name[50];
    float gpa;
} Student;

typedef struct {
    Student students[MAX];
    int size;
} StudentList;

// Function prototypes
void initList(StudentList *list);
void addStudent(StudentList *list, int id, const char *name, float gpa);
void printStudents(const StudentList *list);
void bubbleSort(StudentList *list);
void swap(Student *a, Student *b);

int main() {
    StudentList studentList;
    initList(&studentList);

    addStudent(&studentList, 1, "Alice", 3.5);
    addStudent(&studentList, 2, "Bob", 3.2);
    addStudent(&studentList, 3, "Charlie", 3.8);
    addStudent(&studentList, 4, "Diana", 3.7);
    
    printf("Unsorted Student List:\n");
    printStudents(&studentList);
    
    bubbleSort(&studentList);
    
    printf("\nSorted Student List by GPA:\n");
    printStudents(&studentList);

    return 0;
}

// Function to initialize the student list
void initList(StudentList *list) {
    list->size = 0;
}

// Function to add a student to the list
void addStudent(StudentList *list, int id, const char *name, float gpa) {
    if (list->size < MAX) {
        list->students[list->size].id = id;
        strncpy(list->students[list->size].name, name, 49);
        list->students[list->size].name[49] = '\0';
        list->students[list->size].gpa = gpa;
        list->size++;
    } else {
        printf("Error: Student list is full!\n");
    }
}

// Function to print the list of students
void printStudents(const StudentList *list) {
    for (int i = 0; i < list->size; i++) {
        printf("ID: %d, Name: %s, GPA: %.2f\n", list->students[i].id,
               list->students[i].name, list->students[i].gpa);
    }
}

// Function to sort students using bubble sort based on GPA
void bubbleSort(StudentList *list) {
    for (int i = 0; i < list->size - 1; i++) {
        for (int j = 0; j < list->size - i - 1; j++) {
            if (list->students[j].gpa > list->students[j + 1].gpa) {
                swap(&list->students[j], &list->students[j + 1]);
            }
        }
    }
}

// Function to swap two students
void swap(Student *a, Student *b) {
    Student temp = *a;
    *a = *b;
    *b = temp;
}