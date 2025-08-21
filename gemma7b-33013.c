//Gemma-7B DATASET v1.0 Category: Data mining ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define a structure to store student data
typedef struct student
{
    char name[20];
    int roll_no;
    float marks;
    char grade;
} student;

// Function to calculate the average marks of a student
float calculate_average(student s)
{
    return (s.marks) / 2;
}

// Function to determine the grade of a student
char determine_grade(float marks)
{
    if (marks >= 90)
    {
        return 'A';
    }
    else if (marks >= 80)
    {
        return 'B';
    }
    else if (marks >= 70)
    {
        return 'C';
    }
    else if (marks >= 60)
    {
        return 'D';
    }
    else
    {
        return 'F';
    }
}

int main()
{
    // Create an array of students
    student students[] =
    {
        {"John Doe", 123, 90.5, 'A'},
        {"Jane Doe", 456, 85.2, 'B'},
        {"Peter Pan", 789, 72.3, 'C'},
        {"Mary Poppins", 321, 64.8, 'D'},
        {"Captain Hook", 543, 58.9, 'F'}
    };

    // Calculate the average marks for each student
    for (int i = 0; i < 5; i++)
    {
        students[i].marks = calculate_average(students[i]);
    }

    // Determine the grade for each student
    for (int i = 0; i < 5; i++)
    {
        students[i].grade = determine_grade(students[i].marks);
    }

    // Print the student data
    for (int i = 0; i < 5; i++)
    {
        printf("Name: %s, Roll No: %d, Marks: %.2f, Grade: %c\n", students[i].name, students[i].roll_no, students[i].marks, students[i].grade);
    }

    return 0;
}