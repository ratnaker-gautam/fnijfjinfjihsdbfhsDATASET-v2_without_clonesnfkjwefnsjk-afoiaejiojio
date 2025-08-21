//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int n, i, j, k, score, student_id;
    char name[20], subject[20];

    printf("Enter the number of students: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter the student ID: ");
        scanf("%d", &student_id);

        printf("Enter the student name: ");
        scanf("%s", name);

        printf("Enter the subject: ");
        scanf("%s", subject);

        printf("Enter the score: ");
        scanf("%d", &score);

        k = score;

        if (k >= 90)
        {
            printf("Grade: A\n");
        }
        else if (k >= 80)
        {
            printf("Grade: B\n");
        }
        else if (k >= 70)
        {
            printf("Grade: C\n");
        }
        else if (k >= 60)
        {
            printf("Grade: D\n");
        }
        else
        {
            printf("Grade: F\n");
        }

        printf("--------------------------------------------------------\n");
    }

    return 0;
}