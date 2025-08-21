//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: funny
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int score = 0;
    char answer;
    int question_number = 0;

    // Welcome to the C Online Examination System!
    printf("Welcome to the C Online Examination System, my dear student!\n");

    // Loop until the student answers all questions or chooses to quit
    while (score < 100 && answer != 'q')
    {
        // Display the question
        printf("Question %d: ", question_number + 1);
        question_number++;

        // Get the student's answer
        answer = getchar();

        // Check if the answer is correct
        if (answer == 'a')
        {
            score++;
            printf("Correct! You are a genius!\n");
        }
        else if (answer == 'b')
        {
            score++;
            printf("Good job! You're on the right track.\n");
        }
        else if (answer == 'c')
        {
            score++;
            printf("You're close, but not quite. Try again.\n");
        }
        else
        {
            printf("Oops, that's not the answer. Try again.\n");
        }
    }

    // Thank you for participating
    printf("Thank you for participating in the C Online Examination System. Your score is %d.\n", score);

    // Goodbye
    printf("Goodbye, and may the coding force be with you.\n");

    return 0;
}