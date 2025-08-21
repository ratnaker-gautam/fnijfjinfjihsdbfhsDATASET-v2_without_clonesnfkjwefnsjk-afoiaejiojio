//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LENGTH 20
#define MAX_AGE 100

// Global variables
int num_students = 0;
struct student {
    char name[MAX_NAME_LENGTH];
    int age;
} students[10];

void add_student(struct student *s) {
    if (num_students == 10) {
        printf("Sorry, the class is full! Please try again tomorrow.\n");
        return;
    }

    strcpy(students[num_students].name, s->name);
    students[num_students].age = s->age;
    num_students++;

    printf("Student added: %s (%d years old)\n", students[num_students - 1].name, students[num_students - 1].age);
}

void print_students() {
    printf("Students: \n");
    for (int i = 0; i < num_students; i++) {
        printf("    %s (%d years old)\n", students[i].name, students[i].age);
    }
}

int main() {
    srand(time(NULL));

    // Add students
    struct student s1 = {.name = "Alice", .age = rand() % MAX_AGE};
    struct student s2 = {.name = "Bob", .age = rand() % MAX_AGE};
    struct student s3 = {.name = "Charlie", .age = rand() % MAX_AGE};

    add_student(&s1);
    add_student(&s2);
    add_student(&s3);

    // Print students
    print_students();

    return 0;
}