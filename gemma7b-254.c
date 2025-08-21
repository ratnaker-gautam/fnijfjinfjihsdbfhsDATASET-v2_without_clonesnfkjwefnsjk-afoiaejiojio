//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: creative
#include <stdio.h>
#include <string.h>

void main()
{
    int student_id;
    char student_name[20];
    float marks[5];
    int i;

    // Create a virtual classroom
    printf("Welcome to the Cyber Academy of Learning!\n");
    printf("Please enter your student ID:");
    scanf("%d", &student_id);

    printf("Please enter your student name:");
    scanf("%s", student_name);

    // Get the student's marks
    printf("Enter your marks for each subject:");
    for (i = 0; i < 5; i++)
    {
        scanf("%f", &marks[i]);
    }

    // Calculate the student's average mark
    float average_mark = (marks[0] + marks[1] + marks[2] + marks[3] + marks[4]) / 5;

    // Display the student's results
    printf("Your student ID is: %d\n", student_id);
    printf("Your student name is: %s\n", student_name);
    printf("Your marks are: ");
    for (i = 0; i < 5; i++)
    {
        printf("%f ", marks[i]);
    }
    printf("\n");
    printf("Your average mark is: %.2f\n", average_mark);

    // Award a prize if the student has achieved a certain mark
    if (average_mark >= 90)
    {
        printf("Congratulations! You have won a prize!\n");
    }

    // Thank the student for taking the exam
    printf("Thank you for taking the exam, %s. We wish you all the best in your future endeavors.\n", student_name);

    return 0;
}