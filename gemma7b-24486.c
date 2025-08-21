//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: funny
#include <stdio.h>
#include <stdlib.h>

void main()
{
    // Student information
    char name[20];
    int rollNo;
    float marks;

    // Question bank
    char question[100];
    int questionNo;

    // Exam timer
    int minutes;
    int seconds;

    // Random number generator
    int randomNumber;

    // Start the exam
    printf("Welcome to the C Online Examination System!\n");
    printf("Please provide your name:");
    scanf("%s", name);
    printf("Please provide your roll number:");
    scanf("%d", &rollNo);
    printf("Please provide your marks:");
    scanf("%f", &marks);

    // Generate a random question
    randomNumber = rand() % 10;
    questionNo = randomNumber + 1;
    sprintf(question, "Question %d: %s", questionNo, question);

    // Display the question
    printf("%s\n", question);

    // Start the timer
    minutes = 30;
    seconds = 0;
    while (minutes > 0)
    {
        printf("Time remaining: %d minutes and %d seconds\n", minutes, seconds);
        seconds++;
        if (seconds == 60)
        {
            minutes--;
            seconds = 0;
        }
        sleep(1);
    }

    // End the exam
    printf("Thank you for taking the exam, %s! Your marks are %f.\n", name, marks);
    return 0;
}