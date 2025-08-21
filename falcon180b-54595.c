//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_CHOICES 10
#define MAX_ANSWERS 256
#define PASSING_SCORE 60

typedef struct {
    char question[MAX_QUESTIONS];
    char choiceA[MAX_CHOICES][MAX_ANSWERS];
    char choiceB[MAX_CHOICES][MAX_ANSWERS];
    char choiceC[MAX_CHOICES][MAX_ANSWERS];
    char choiceD[MAX_CHOICES][MAX_ANSWERS];
    char answer[MAX_ANSWERS];
    int score;
} Question;

void generateQuestions(Question questions[])
{
    int i, j;

    for (i = 0; i < MAX_QUESTIONS; i++) {
        questions[i].score = 0;
        sprintf(questions[i].question, "Question %d", i+1);
        for (j = 0; j < MAX_CHOICES; j++) {
            sprintf(questions[i].choiceA[j], "Choice A %d", j+1);
            sprintf(questions[i].choiceB[j], "Choice B %d", j+1);
            sprintf(questions[i].choiceC[j], "Choice C %d", j+1);
            sprintf(questions[i].choiceD[j], "Choice D %d", j+1);
        }
        strcpy(questions[i].answer, "A");
    }
}

int main()
{
    int i, j, numQuestions, score = 0;
    Question questions[MAX_QUESTIONS];
    char choice;

    srand(time(NULL));
    numQuestions = rand() % MAX_QUESTIONS + 1;

    generateQuestions(questions);

    printf("Online Examination System\n");
    printf("------------------------\n");

    for (i = 0; i < numQuestions; i++) {
        printf("Question %d: %s\n", i+1, questions[i].question);
        for (j = 0; j < MAX_CHOICES; j++) {
            printf("%c. %s\n", 'A'+j, questions[i].choiceA[j]);
        }
        printf("Enter your solution (A/B/C/D): ");
        scanf(" %c", &choice);
        if (choice == questions[i].answer[0]) {
            score++;
        }
    }

    printf("\nYour final score is: %d out of %d (%d%%)\n", score, numQuestions, (int)((float)score/numQuestions*100));

    return 0;
}