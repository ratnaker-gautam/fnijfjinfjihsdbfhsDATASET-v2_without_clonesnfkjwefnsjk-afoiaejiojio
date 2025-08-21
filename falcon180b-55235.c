//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_ROWS 100
#define MAX_COLS 100

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    float grade;
} Student;

typedef struct {
    char name[MAX_NAME_LEN];
    int num_students;
    Student students[MAX_ROWS][MAX_COLS];
} Class;

void init_class(Class *class, char *name, int num_students) {
    strcpy(class->name, name);
    class->num_students = num_students;
}

void add_student(Class *class, char *name, int age, float grade) {
    int row = 0;
    int col = 0;

    while (row < MAX_ROWS && col < MAX_COLS) {
        if (class->students[row][col].name[0] == '\0') {
            strcpy(class->students[row][col].name, name);
            class->students[row][col].age = age;
            class->students[row][col].grade = grade;
            return;
        }
        row++;
        col++;
    }

    printf("Error: Class is full!\n");
}

void print_class(Class *class) {
    printf("Class name: %s\n", class->name);
    printf("Number of students: %d\n", class->num_students);

    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (class->students[i][j].name[0]!= '\0') {
                printf("Student name: %s\n", class->students[i][j].name);
                printf("Age: %d\n", class->students[i][j].age);
                printf("Grade: %.2f\n", class->students[i][j].grade);
                printf("\n");
            }
        }
    }
}

int main() {
    Class my_class;
    init_class(&my_class, "My Class", 5);

    add_student(&my_class, "John", 18, 85.5);
    add_student(&my_class, "Jane", 19, 90.0);
    add_student(&my_class, "Bob", 20, 95.5);
    add_student(&my_class, "Alice", 21, 88.0);
    add_student(&my_class, "Charlie", 22, 92.5);

    print_class(&my_class);

    return 0;
}