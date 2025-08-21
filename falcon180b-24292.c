//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 1000

typedef struct {
    char name[50];
    int roll_no;
    int marks;
} Student;

typedef struct {
    int num_students;
    Student students[MAX_SIZE];
} Class;

void addStudent(Class *class, char *name, int roll_no, int marks) {
    int i;
    for (i = 0; i < class->num_students; i++) {
        if (strcmp(class->students[i].name, name) == 0) {
            printf("Student already exists.\n");
            return;
        }
    }
    strcpy(class->students[class->num_students].name, name);
    class->students[class->num_students].roll_no = roll_no;
    class->students[class->num_students].marks = marks;
    class->num_students++;
}

void displayStudents(Class *class) {
    int i;
    for (i = 0; i < class->num_students; i++) {
        printf("%s %d %d\n", class->students[i].name, class->students[i].roll_no, class->students[i].marks);
    }
}

int main() {
    int choice;
    char name[50];
    int roll_no, marks;
    Class class;

    class.num_students = 0;

    do {
        printf("1. Add student\n2. Display students\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter roll number: ");
                scanf("%d", &roll_no);
                printf("Enter marks: ");
                scanf("%d", &marks);
                addStudent(&class, name, roll_no, marks);
                break;
            case 2:
                displayStudents(&class);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}