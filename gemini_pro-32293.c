//GEMINI-pro DATASET v1.0 Category: Educational ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_AGE 150
#define MAX_STUDENTS 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    float gpa;
} Student;

typedef struct {
    Student students[MAX_STUDENTS];
    int num_students;
} Class;

void print_student(Student s) {
    printf("Name: %s\n", s.name);
    printf("Age: %d\n", s.age);
    printf("GPA: %.2f\n", s.gpa);
    printf("\n");
}

void print_class(Class c) {
    for (int i = 0; i < c.num_students; i++) {
        print_student(c.students[i]);
    }
}

void add_student(Class *c, Student s) {
    if (c->num_students < MAX_STUDENTS) {
        c->students[c->num_students] = s;
        c->num_students++;
    }
}

int main() {
    // Create a class
    Class c;
    c.num_students = 0;

    // Add some students to the class
    Student s1 = {"John Smith", 20, 3.5};
    add_student(&c, s1);
    Student s2 = {"Jane Doe", 21, 3.7};
    add_student(&c, s2);
    Student s3 = {"Michael Jones", 22, 3.9};
    add_student(&c, s3);

    // Print the class
    print_class(c);

    return 0;
}