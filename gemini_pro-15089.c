//GEMINI-pro DATASET v1.0 Category: Data mining ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int age;
    char *name;
    float gpa;
} student_t;

int main() {
    // Create an array of students
    student_t students[] = {
        {20, "Alice", 3.5},
        {21, "Bob", 3.0},
        {22, "Carol", 3.8},
        {23, "Dave", 2.9},
        {24, "Eve", 3.2}
    };

    // Calculate the average age of the students
    int average_age = 0;
    for (int i = 0; i < 5; i++) {
        average_age += students[i].age;
    }
    average_age /= 5;

    // Print the average age of the students
    printf("The average age of the students is %d\n", average_age);

    // Calculate the average GPA of the students
    float average_gpa = 0;
    for (int i = 0; i < 5; i++) {
        average_gpa += students[i].gpa;
    }
    average_gpa /= 5;

    // Print the average GPA of the students
    printf("The average GPA of the students is %.2f\n", average_gpa);

    // Find the oldest student
    student_t oldest_student = students[0];
    for (int i = 1; i < 5; i++) {
        if (students[i].age > oldest_student.age) {
            oldest_student = students[i];
        }
    }

    // Print the name of the oldest student
    printf("The oldest student is %s\n", oldest_student.name);

    // Find the student with the highest GPA
    student_t highest_gpa = students[0];
    for (int i = 1; i < 5; i++) {
        if (students[i].gpa > highest_gpa.gpa) {
            highest_gpa = students[i];
        }
    }

    // Print the name of the student with the highest GPA
    printf("The student with the highest GPA is %s\n", highest_gpa.name);

    return 0;
}