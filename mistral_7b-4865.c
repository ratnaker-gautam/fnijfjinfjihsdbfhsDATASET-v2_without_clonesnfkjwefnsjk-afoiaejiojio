//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_STUDENTS 100

typedef struct student {
    char name[MAX_NAME_LENGTH];
    int roll_no;
    struct student *next;
} Student;

int main() {
    Student *head = NULL;
    Student *new_student = NULL;
    int i;

    printf("\n*** WELCOME TO THE EXCITING STUDENT MEMORY MANAGEMENT PROGRAM! ***\n");

    printf("\nAllocating memory for student head...\n");
    head = (Student *) malloc(sizeof(Student));
    if (head == NULL) {
        printf("\nOOPS! Couldn't allocate memory for student head! Exiting...\n");
        return 1;
    }
    memset(head->name, '\0', MAX_NAME_LENGTH);
    head->roll_no = 0;
    head->next = NULL;

    printf("\nAllocating memory for %d students...\n", MAX_STUDENTS);
    for (i = 0; i < MAX_STUDENTS; i++) {
        printf("\nAllocating memory for student %d...\n", i + 1);
        new_student = (Student *) malloc(sizeof(Student));
        if (new_student == NULL) {
            printf("\nOut of memory! Exiting...\n");
            free_students(head);
            return 1;
        }
        printf("Enter name for student %d: ", i + 1);
        fgets(new_student->name, MAX_NAME_LENGTH, stdin);
        new_student->roll_no = i + 1;
        new_student->next = NULL;

        if (head->next == NULL) {
            head->next = new_student;
        } else {
            Student *temp = head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = new_student;
        }
    }

    printf("\nStudents added successfully! Displaying student list...\n");
    Student *temp = head;
    while (temp != NULL) {
        printf("\nStudent %d: Name = %s, Roll No = %d", temp->roll_no, temp->name, temp->roll_no);
        temp = temp->next;
    }

    printf("\nFreeing memory for students...\n");
    free_students(head);

    printf("\nMemory freed successfully! Exiting...\n");
    return 0;
}

void free_students(Student *head) {
    Student *temp = NULL;
    Student *next = NULL;

    while (head != NULL) {
        next = head->next;
        free(head);
        head = next;
    }
}