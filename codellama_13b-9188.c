//Code Llama-13B DATASET v1.0 Category: Educational ; Style: portable
// Educational example program in a portable style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for a student
typedef struct {
    char name[20];
    int age;
    float gpa;
} Student;

// Define the structure for a class
typedef struct {
    char name[20];
    int num_students;
    Student students[10];
} Class;

// Function to add a student to a class
void add_student(Class *class, Student student) {
    if (class->num_students < 10) {
        class->students[class->num_students] = student;
        class->num_students++;
    } else {
        printf("Class is full\n");
    }
}

// Function to remove a student from a class
void remove_student(Class *class, int index) {
    if (index >= 0 && index < class->num_students) {
        class->students[index] = class->students[class->num_students - 1];
        class->num_students--;
    } else {
        printf("Invalid index\n");
    }
}

// Function to print the students in a class
void print_students(Class *class) {
    int i;
    for (i = 0; i < class->num_students; i++) {
        printf("%s is %d years old and has a GPA of %.2f\n", class->students[i].name, class->students[i].age, class->students[i].gpa);
    }
}

int main() {
    // Create a class with 5 students
    Class class = {"English", 5};
    Student students[5];
    strcpy(students[0].name, "Alice");
    students[0].age = 15;
    students[0].gpa = 3.5;
    strcpy(students[1].name, "Bob");
    students[1].age = 16;
    students[1].gpa = 4.0;
    strcpy(students[2].name, "Charlie");
    students[2].age = 17;
    students[2].gpa = 3.8;
    strcpy(students[3].name, "David");
    students[3].age = 18;
    students[3].gpa = 4.5;
    strcpy(students[4].name, "Eve");
    students[4].age = 19;
    students[4].gpa = 4.0;

    // Add students to the class
    add_student(&class, students[0]);
    add_student(&class, students[1]);
    add_student(&class, students[2]);
    add_student(&class, students[3]);
    add_student(&class, students[4]);

    // Print the students in the class
    print_students(&class);

    // Remove a student from the class
    remove_student(&class, 3);

    // Print the students in the class again
    print_students(&class);

    return 0;
}