//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define MAX_ANSWERS 4

typedef struct Question
{
    char question[200];
    char answers[MAX_ANSWERS][20];
    int correctAnswerIndex;
} Question;

void displayQuestions(Question **questions)
{
    for (int i = 0; i < MAX_QUESTIONS; i++)
    {
        printf("%s", questions[i]->question);
        printf("\n");

        for (int j = 0; j < MAX_ANSWERS; j++)
        {
            printf("  %s", questions[i]->answers[j]);
            printf("\n");
        }

        printf("\n");
    }
}

int main()
{
    Question questions[MAX_QUESTIONS] =
    {
        {"What is the meaning of the word 'entrepreneur'?",
           {"a. A person who is good at business", "b. A person who is creative", "c. A person who is wealthy", "d. A person who is ambitious"},
           1},

        {"Which scientist invented the theory of relativity?",
           {"a. Albert Einstein", "b. Isaac Newton", "c. Charles Darwin", "d. Galileo Galilei"},
           0},

        {"Which planet is the largest in the solar system?",
           {"a. Mars", "b. Earth", "c. Jupiter", "d. Saturn"},
           2},

        // Add more questions here...
    };

    displayQuestions(questions);

    return 0;
}