//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void main()
{
    // Define a structure to store information about a student
    typedef struct Student
    {
        char name[50];
        int rollno;
        float marks;
    } Student;

    // Create an array of students
    Student students[100];

    // Initialize the students' data
    for (int i = 0; i < 100; i++)
    {
        students[i].name[0] = '\0';
        students[i].rollno = 0;
        students[i].marks = 0.0;
    }

    // Get the students' names, roll numbers, and marks
    printf("Enter the name, roll number, and marks of each student:\n");
    for (int i = 0; i < 100; i++)
    {
        printf("Student %d:\n", i + 1);
        scanf("%s %d %f", students[i].name, &students[i].rollno, &students[i].marks);
    }

    // Calculate the average marks for each student
    for (int i = 0; i < 100; i++)
    {
        students[i].marks = students[i].marks / 2;
    }

    // Print the students' average marks
    printf("The average marks for each student are:\n");
    for (int i = 0; i < 100; i++)
    {
        printf("Student %d: %.2f\n", i + 1, students[i].marks);
    }

    // Free the memory allocated for the students
    free(students);

    return;
}