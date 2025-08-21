//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_ANSWERS 26
#define PASS_MARK 50

struct question {
    char question[100];
    char option1[50];
    char option2[50];
    char option3[50];
    char option4[50];
    char answer[2];
    int mark;
};

void main() {
    int num_questions, i, j, correct_answers = 0, total_questions = 0;
    char ch;
    struct question questions[MAX_QUESTIONS];

    printf("Welcome to the Online Examination System!\n");
    printf("Enter the number of questions (1 to %d): ", MAX_QUESTIONS);
    scanf("%d", &num_questions);

    for (i = 0; i < num_questions; i++) {
        printf("\nEnter question %d:\n", i+1);
        scanf("%s", questions[i].question);

        printf("Enter option 1:\n");
        scanf("%s", questions[i].option1);

        printf("Enter option 2:\n");
        scanf("%s", questions[i].option2);

        printf("Enter option 3:\n");
        scanf("%s", questions[i].option3);

        printf("Enter option 4:\n");
        scanf("%s", questions[i].option4);

        printf("Enter the correct answer (A/B/C/D): ");
        scanf(" %c", &questions[i].answer[0]);
        printf("Enter the mark for this question: ");
        scanf("%d", &questions[i].mark);
    }

    printf("\n\nExamination begins...\n");
    for (i = 0; i < num_questions; i++) {
        printf("\nQuestion %d:\n%s", i+1, questions[i].question);
        for (j = 0; j < MAX_OPTIONS; j++) {
            printf("\n%c. %s", j+1, questions[i].option1);
        }
        printf("\nEnter your answer: ");
        scanf(" %c", &ch);
        if (ch == questions[i].answer[0]) {
            printf("\nCorrect answer! You got %d marks for this question.\n", questions[i].mark);
            correct_answers++;
        } else {
            printf("\nWrong answer! You got 0 marks for this question.\n");
        }
        total_questions++;
    }

    printf("\n\nExamination ends...\n");
    printf("You answered %d out of %d questions correctly.\n", correct_answers, total_questions);
    if (correct_answers >= PASS_MARK) {
        printf("Congratulations! You passed the examination.\n");
    } else {
        printf("Sorry! You failed the examination.\n");
    }

    return 0;
}