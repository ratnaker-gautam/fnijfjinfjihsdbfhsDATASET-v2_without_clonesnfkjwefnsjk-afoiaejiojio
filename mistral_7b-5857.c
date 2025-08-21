//MISTRAL-7B DATASET v1.0 Category: Online Examination System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4
#define MAX_NAME_LEN 20
#define MAX_ANSWER_LEN 20

typedef struct {
    char question[MAX_QUESTIONS][100];
    char options[MAX_QUESTIONS][MAX_OPTIONS][MAX_ANSWER_LEN];
    char answer[MAX_QUESTIONS][MAX_ANSWER_LEN];
} QuestionBank;

QuestionBank qb;
int numQuestions = 0;
int score = 0;
int currentQuestion = 0;

void initQuestionBank() {
    strcpy(qb.question[numQuestions], "What is the capital city of France?");
    strcpy(qb.answer[numQuestions], "Paris");

    strcpy(qb.options[numQuestions][0], "London");
    strcpy(qb.options[numQuestions][1], "Madrid");
    strcpy(qb.options[numQuestions][2], "Paris");
    strcpy(qb.options[numQuestions][3], "Berlin");

    numQuestions++;

    strcpy(qb.question[numQuestions], "What is the largest planet in our solar system?");
    strcpy(qb.answer[numQuestions], "Jupiter");

    strcpy(qb.options[numQuestions][0], "Mars");
    strcpy(qb.options[numQuestions][1], "Venus");
    strcpy(qb.options[numQuestions][2], "Saturn");
    strcpy(qb.options[numQuestions][3], "Jupiter");

    numQuestions++;

    strcpy(qb.question[numQuestions], "What is the smallest prime number?");
    strcpy(qb.answer[numQuestions], "2");

    strcpy(qb.options[numQuestions][0], "3");
    strcpy(qb.options[numQuestions][1], "5");
    strcpy(qb.options[numQuestions][2], "7");
    strcpy(qb.options[numQuestions][3], "4");

    numQuestions++;
}

void printQuestion() {
    printf("\nQuestion %d:\n", currentQuestion + 1);
    printf("%s\n", qb.question[currentQuestion]);

    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("%d. %s\n", i + 1, qb.options[currentQuestion][i]);
    }
}

void getAnswer() {
    char userAnswer[MAX_ANSWER_LEN];
    int choice;

    scanf("%s", userAnswer);
    choice = toupper(userAnswer[0]) - 'A' + 1;

    if (choice >= 1 && choice <= MAX_OPTIONS && strcmp(qb.answer[currentQuestion], qb.options[currentQuestion][choice - 1]) == 0) {
        score++;
        printf("Correct Answer!\n");
    } else {
        printf("Incorrect Answer! The correct answer was %s.\n", qb.answer[currentQuestion]);
    }
}

void nextQuestion() {
    currentQuestion++;

    if (currentQuestion < numQuestions) {
        printQuestion();
        getAnswer();
    } else {
        printf("\nExamination Completed!\nYour Score is %d out of %d.\n", score, numQuestions);
        exit(0);
    }
}

int main() {
    srand(time(NULL));

    initQuestionBank();

    currentQuestion = rand() % numQuestions;
    printQuestion();
    getAnswer();

    while (currentQuestion < numQuestions) {
        nextQuestion();
    }

    return 0;
}