//Gemma-7B DATASET v1.0 Category: Searching algorithm ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store a student's information
struct Student {
    char name[50];
    int roll_no;
    float marks;
};

// Function to compare students based on their marks
int compare_students(struct Student *a, struct Student *b) {
    return (int) (a->marks - b->marks);
}

// Function to search for a student based on their roll number
struct Student *search_student(struct Student *students, int num_students, int roll_no) {
    for (int i = 0; i < num_students; i++) {
        if (students[i].roll_no == roll_no) {
            return &students[i];
        }
    }

    return NULL;
}

int main() {
    // Create an array of students
    struct Student students[] = {
        {"John Doe", 123, 90.0},
        {"Jane Doe", 456, 85.0},
        {"Peter Pan", 789, 95.0},
        {"Mary Poppins", 321, 80.0},
        {"Theodor Seuss", 543, 82.0}
    };

    // Number of students
    int num_students = 5;

    // Roll number of the student to be searched for
    int roll_no = 123;

    // Search for the student
    struct Student *student = search_student(students, num_students, roll_no);

    // If the student is found, print their information
    if (student) {
        printf("Name: %s\n", student->name);
        printf("Roll No: %d\n", student->roll_no);
        printf("Marks: %.2f\n", student->marks);
    } else {
        printf("Student not found.\n");
    }

    return 0;
}