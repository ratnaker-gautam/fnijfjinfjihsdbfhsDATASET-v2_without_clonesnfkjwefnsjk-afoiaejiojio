//Gemma-7B DATASET v1.0 Category: Data mining ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to store student data
struct student {
    char name[50];
    int roll_no;
    float marks;
    char grade;
};

// Function to calculate the average marks of a student
float calculate_average(struct student student) {
    return (student.marks) / 3;
}

// Function to determine the grade of a student
char determine_grade(float marks) {
    if (marks >= 90) {
        return 'A';
    } else if (marks >= 80) {
        return 'B';
    } else if (marks >= 70) {
        return 'C';
    } else if (marks >= 60) {
        return 'D';
    } else {
        return 'F';
    }
}

int main() {
    // Create an array of students
    struct student students[] = {
        {"John Doe", 1234, 90.5, 'A'},
        {"Jane Doe", 5678, 85.2, 'B'},
        {"Peter Pan", 3214, 78.9, 'C'},
        {"Mary Poppins", 9841, 62.1, 'D'},
        {"The Wizard of Oz", 2468, 54.3, 'F'}
    };

    // Calculate the average marks and grade for each student
    for (int i = 0; i < 5; i++) {
        students[i].marks = calculate_average(students[i]);
        students[i].grade = determine_grade(students[i].marks);
    }

    // Print the student data
    for (int i = 0; i < 5; i++) {
        printf("Name: %s\n", students[i].name);
        printf("Roll No: %d\n", students[i].roll_no);
        printf("Marks: %.2f\n", students[i].marks);
        printf("Grade: %c\n", students[i].grade);
        printf("\n");
    }

    return 0;
}