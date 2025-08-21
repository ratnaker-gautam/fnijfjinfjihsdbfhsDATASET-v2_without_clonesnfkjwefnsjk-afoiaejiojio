//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void main()
{
    // Define the examination system structure
    struct Examination
    {
        char name[50];
        int rollNo;
        float marks[5];
    };

    // Create an array of examination system structures
    struct Examination students[100];

    // Get the number of students
    int numStudents = 0;

    // Loop to get the details of each student
    while (1)
    {
        // Get the student's name, roll number, and marks
        printf("Enter student's name: ");
        scanf("%s", students[numStudents].name);

        printf("Enter student's roll number: ");
        scanf("%d", &students[numStudents].rollNo);

        printf("Enter student's marks: ");
        scanf("%f", &students[numStudents].marks[0]);
        scanf("%f", &students[numStudents].marks[1]);
        scanf("%f", &students[numStudents].marks[2]);
        scanf("%f", &students[numStudents].marks[3]);
        scanf("%f", &students[numStudents].marks[4]);

        // Increment the number of students
        numStudents++;

        // Check if the student wants to continue
        char continueChoice;
        printf("Do you want to continue? (Y/N): ");
        scanf("%c", &continueChoice);

        // If the student does not want to continue, break out of the loop
        if (continueChoice != 'Y')
        {
            break;
        }
    }

    // Calculate the average marks for each student
    for (int i = 0; i < numStudents; i++)
    {
        float totalMarks = 0.0;
        for (int j = 0; j < 5; j++)
        {
            totalMarks += students[i].marks[j];
        }
        students[i].marks[5] = totalMarks / 5.0;
    }

    // Print the results of each student
    printf("Results:\n");
    for (int i = 0; i < numStudents; i++)
    {
        printf("Name: %s\n", students[i].name);
        printf("Roll Number: %d\n", students[i].rollNo);
        printf("Marks: %.2f\n", students[i].marks[5]);
        printf("\n");
    }

    return 0;
}