//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    char name[50];
    int age;
    char major[50];
};

struct Student students[10];
int num_students = 0;

void add_student(struct Student* student) {
    if (num_students == 10) {
        printf("Database is full!\n");
        return;
    }
    strcpy(students[num_students].name, student->name);
    students[num_students].age = student->age;
    strcpy(students[num_students].major, student->major);
    num_students++;
}

void display_students() {
    for (int i = 0; i < num_students; i++) {
        printf("Name: %s\n", students[i].name);
        printf("Age: %d\n", students[i].age);
        printf("Major: %s\n", students[i].major);
        printf("\n");
    }
}

int main() {
    struct Student student1;
    strcpy(student1.name, "John Doe");
    student1.age = 20;
    strcpy(student1.major, "Computer Science");

    struct Student student2;
    strcpy(student2.name, "Jane Smith");
    student2.age = 22;
    strcpy(student2.major, "Mathematics");

    add_student(&student1);
    add_student(&student2);

    display_students();

    return 0;
}