//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void main()
{
    system("cls");
    int student_id;
    char student_name[20];
    float marks[5];
    char grade;

    printf("Welcome to the Romantic C Online Examination System!\n");
    printf("Please enter your student ID: ");
    scanf("%d", &student_id);

    printf("Please enter your student name: ");
    scanf("%s", student_name);

    printf("Please enter your marks in the following subjects: \n");
    printf("1. English\n");
    printf("2. Mathematics\n");
    printf("3. Science\n");
    printf("4. History\n");
    printf("5. Tamil\n");
    scanf("%f", marks);

    marks[0] = marks[0] * 0.2;
    marks[1] = marks[1] * 0.25;
    marks[2] = marks[2] * 0.3;
    marks[3] = marks[3] * 0.2;
    marks[4] = marks[4] * 0.2;

    float total_marks = marks[0] + marks[1] + marks[2] + marks[3] + marks[4];
    float average_marks = total_marks / 5;

    grade = 'A';
    if (average_marks < 50)
    {
        grade = 'F';
    }
    else if (average_marks < 60)
    {
        grade = 'B';
    }
    else if (average_marks < 70)
    {
        grade = 'C';
    }

    printf("Your student ID: %d\n", student_id);
    printf("Your student name: %s\n", student_name);
    printf("Your total marks: %.2f\n", total_marks);
    printf("Your average marks: %.2f\n", average_marks);
    printf("Your grade: %c\n", grade);

    printf("Thank you for using the Romantic C Online Examination System!\n");

    return 0;
}