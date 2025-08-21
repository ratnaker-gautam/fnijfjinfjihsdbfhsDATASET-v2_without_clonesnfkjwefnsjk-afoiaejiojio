//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    system("CLS");
    printf("**C Online Examination System**\n");
    printf("------------------------\n");

    // Generate random questions
    int numQuestions = rand() % 10 + 1;
    printf("Number of questions: %d\n", numQuestions);

    // Create an array of questions
    char **questions = (char **)malloc(numQuestions * sizeof(char *));
    for (int i = 0; i < numQuestions; i++)
    {
        questions[i] = (char *)malloc(100 * sizeof(char));
        sprintf(questions[i], "Question %d: ", i + 1);
        // Insert your own question logic here
        sprintf(questions[i] + 20, "Answer: ");
    }

    // Set a timer
    time_t start = time(NULL);
    printf("Time started: %s\n", asctime(localtime(&start)));

    // Display the questions
    for (int i = 0; i < numQuestions; i++)
    {
        printf("%s\n", questions[i]);
    }

    // Get the student's answer
    char answer[100];
    printf("Enter your answer: ");
    scanf("%s", answer);

    // Check the answer
    int isCorrect = 0;
    for (int i = 0; i < numQuestions; i++)
    {
        if (strcmp(answer, questions[i]) == 0)
        {
            isCorrect = 1;
        }
    }

    // Display the results
    printf("Your answer: %s\n", answer);
    if (isCorrect)
    {
        printf("Congratulations! You have completed the examination.\n");
    }
    else
    {
        printf("Sorry, your answer is incorrect.\n");
    }

    // End the timer
    time_t end = time(NULL);
    printf("Time ended: %s\n", asctime(localtime(&end)));

    // Calculate the time taken
    int timeTaken = end - start;
    printf("Time taken: %d minutes and %d seconds\n", timeTaken / 60, timeTaken % 60);

    // Free the memory
    for (int i = 0; i < numQuestions; i++)
    {
        free(questions[i]);
    }
    free(questions);

    return 0;
}