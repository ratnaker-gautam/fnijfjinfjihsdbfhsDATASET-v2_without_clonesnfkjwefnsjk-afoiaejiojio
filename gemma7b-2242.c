//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the student structure
typedef struct student {
    char name[50];
    int roll_no;
    float marks;
} student;

// Function to compare two students
int compare_students(student a, student b) {
    return a.marks - b.marks;
}

// Function to generate a random number
int generate_random_number() {
    return rand() % 100;
}

// Function to create a student
student create_student() {
    student s;
    s.name[0] = '\0';
    s.roll_no = generate_random_number();
    s.marks = generate_random_number();
    return s;
}

// Function to display a student
void display_student(student s) {
    printf("Name: %s\n", s.name);
    printf("Roll No: %d\n", s.roll_no);
    printf("Marks: %.2f\n", s.marks);
}

int main() {
    // Create an array of students
    student students[10];

    // Populate the array of students
    for (int i = 0; i < 10; i++) {
        students[i] = create_student();
    }

    // Sort the students by marks
    qsort(students, 10, sizeof(student), compare_students);

    // Display the sorted students
    for (int i = 0; i < 10; i++) {
        display_student(students[i]);
    }

    return 0;
}