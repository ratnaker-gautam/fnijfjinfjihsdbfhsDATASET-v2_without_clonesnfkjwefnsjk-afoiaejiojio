//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void main()
{
    // Create a list of students
    struct student
    {
        char name[20];
        int roll_no;
        float marks;
    } students[100];

    // Initialize the students
    for (int i = 0; i < 100; i++)
    {
        students[i].name[0] = '\0';
        students[i].roll_no = 0;
        students[i].marks = 0.0f;
    }

    // Get the number of students
    int num_students;
    printf("Enter the number of students: ");
    scanf("%d", &num_students);

    // Get the student information
    for (int i = 0; i < num_students; i++)
    {
        printf("Enter the name of student %d: ", i + 1);
        scanf("%s", students[i].name);

        printf("Enter the roll number of student %d: ", i + 1);
        scanf("%d", &students[i].roll_no);

        printf("Enter the marks of student %d: ", i + 1);
        scanf("%f", &students[i].marks);
    }

    // Calculate the average marks
    float avg_marks = 0.0f;
    for (int i = 0; i < num_students; i++)
    {
        avg_marks += students[i].marks;
    }

    // Print the average marks
    printf("The average marks are: %.2f", avg_marks / num_students);
}