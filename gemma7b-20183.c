//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10

int main()
{
    // Define an array of questions
    char *questions[MAX_QUESTIONS] = {"What is the meaning of life?", "Who invented the telephone?", "What is the capital of France?",
        "What is the sound of one hand clapping?", "What is the square of 5?", "What is the meaning of the word 'entrepreneur'?",
        "What is the chemical formula for sulfuric acid?", "What is the square root of 16?", "What is the meaning of the word 'prodigy'",
        "What is the most populous country in the world?"};

    // Define an array of answers
    char *answers[MAX_QUESTIONS] = {"To exist", "Alexander Graham Bell", "Paris", "A dull sound", "25", "A person who starts and manages businesses",
        "H2SO4", "4", "A person with exceptional talent", "China"};

    // Initialize the number of questions
    int numQuestions = 0;

    // Loop over the questions and display them
    for (int i = 0; i < MAX_QUESTIONS; i++)
    {
        printf("%d. %s\n", numQuestions + 1, questions[i]);
        numQuestions++;
    }

    // Get the user's answer
    char answer[MAX_QUESTIONS];

    // Validate the user's answer
    int validAnswer = 0;
    while (!validAnswer)
    {
        printf("Enter your answer: ");
        scanf("%s", answer);

        for (int i = 0; i < MAX_QUESTIONS; i++)
        {
            if (strcmp(answer, answers[i]) == 0)
            {
                validAnswer = 1;
            }
        }

        if (!validAnswer)
        {
            printf("Invalid answer. Please try again.\n");
        }
    }

    // Display the results
    printf("Your answer: %s\n", answer);
    printf("The correct answer: %s\n", answers[numQuestions - 1]);

    return 0;
}