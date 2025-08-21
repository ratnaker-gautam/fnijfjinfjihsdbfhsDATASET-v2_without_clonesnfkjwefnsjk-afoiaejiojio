//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void main()
{
    system("cls");
    int student_id;
    char student_name[20];
    int marks[100];
    int i, total_marks = 0, average_marks = 0;

    printf("Enter student ID: ");
    scanf("%d", &student_id);

    printf("Enter student name: ");
    scanf("%s", student_name);

    for (i = 0; i < 10; i++)
    {
        printf("Enter marks for subject %d: ", i + 1);
        scanf("%d", &marks[i]);
        total_marks += marks[i];
    }

    average_marks = total_marks / 10;

    printf("\nStudent ID: %d", student_id);
    printf("\nStudent Name: %s", student_name);
    printf("\nTotal Marks: %d", total_marks);
    printf("\nAverage Marks: %d", average_marks);

    if (average_marks >= 80)
    {
        printf("\nGrade: A");
    }
    else if (average_marks >= 60)
    {
        printf("\nGrade: B");
    }
    else if (average_marks >= 40)
    {
        printf("\nGrade: C");
    }
    else
    {
        printf("\nGrade: F");
    }

    printf("\nThank you for using the online examination system.");

    return 0;
}