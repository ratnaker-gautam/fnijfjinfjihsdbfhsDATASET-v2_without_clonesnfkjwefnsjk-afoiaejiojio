//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int age;
    float grade;
} Student;

typedef struct {
    int num_students;
    Student students[MAX_SIZE];
} Class;

void add_student(Class* c, char* name, int age, float grade) {
    if (c->num_students >= MAX_SIZE) {
        printf("Error: Class is full.\n");
        return;
    }
    strcpy(c->students[c->num_students].name, name);
    c->students[c->num_students].age = age;
    c->students[c->num_students].grade = grade;
    c->num_students++;
}

void print_class(Class c) {
    printf("Class:\n");
    printf("Number of Students: %d\n", c.num_students);
    for (int i = 0; i < c.num_students; i++) {
        printf("Name: %s\n", c.students[i].name);
        printf("Age: %d\n", c.students[i].age);
        printf("Grade: %.2f\n\n", c.students[i].grade);
    }
}

int main() {
    Class my_class;
    my_class.num_students = 0;

    add_student(&my_class, "John", 18, 90.5);
    add_student(&my_class, "Jane", 19, 85.3);
    add_student(&my_class, "Bob", 20, 92.7);

    print_class(my_class);

    return 0;
}