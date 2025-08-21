//Falcon2-11B DATASET v1.0 Category: Data structures visualization ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

// A data structure to store student information
struct student {
    char name[100];
    int age;
    float gpa;
};

// A data structure to store the students
struct students {
    struct student students[10];
    int count;
};

// Function to add a new student to the list
void add_student(struct students* students, char* name, int age, float gpa) {
    if (students->count >= 10) {
        printf("Student list is full, cannot add more students.\n");
        return;
    }

    struct student new_student = {name, age, gpa};
    students->students[students->count] = new_student;
    students->count++;

    printf("Added %s, age: %d, GPA: %.2f\n", name, age, gpa);
}

// Function to print all the students in the list
void print_students(struct students* students) {
    printf("Student list:\n");
    for (int i = 0; i < students->count; i++) {
        printf("%-20s %d %.2f\n", students->students[i].name, students->students[i].age, students->students[i].gpa);
    }
}

int main() {
    struct students students = {0, 0};

    // Add some students to the list
    add_student(&students, "John Doe", 20, 3.5);
    add_student(&students, "Jane Smith", 19, 3.9);
    add_student(&students, "Bob Johnson", 22, 3.2);

    // Print all the students in the list
    print_students(&students);

    return 0;
}