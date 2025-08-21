//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10

struct question
{
    char question[100];
    char option1[100];
    char option2[100];
    char option3[100];
    char option4[100];
    char correct_answer[100];
};

void display_menu(char *menu[], int num_options)
{
    printf("\n");
    printf("Select an option:\n");
    for (int i = 0; i < num_options; i++)
    {
        printf("%d. %s\n", i + 1, menu[i]);
    }
}

int main()
{
    struct question questions[MAX_QUESTIONS];
    int num_questions = 0;
    int correct_answers = 0;

    printf("\nWelcome to the Ada Lovelace Online Examination System!\n");

    while (num_questions < MAX_QUESTIONS)
    {
        printf("\nEnter a question (or type 'done' to finish):\n");
        fgets(questions[num_questions].question, 100, stdin);
        if (strcmp(questions[num_questions].question, "done") == 0)
        {
            break;
        }
        printf("\nEnter the correct answer (A, B, C, or D):\n");
        fgets(questions[num_questions].correct_answer, 100, stdin);
        num_questions++;
    }

    printf("\nStarting the exam...\n");

    int current_question = 0;
    while (current_question < num_questions)
    {
        printf("\nQuestion %d:\n%s\n", current_question + 1, questions[current_question].question);
        char answer[100];
        printf("\nEnter your answer (A, B, C, or D):\n");
        fgets(answer, 100, stdin);

        if (strcmp(answer, questions[current_question].correct_answer) == 0)
        {
            printf("\nCorrect!\n");
            correct_answers++;
        }
        else
        {
            printf("\nIncorrect. The correct answer is: %s\n", questions[current_question].correct_answer);
        }

        current_question++;
    }

    printf("\nExam complete.\n");
    printf("You got %d out of %d questions correct.\n", correct_answers, num_questions);

    return 0;
}