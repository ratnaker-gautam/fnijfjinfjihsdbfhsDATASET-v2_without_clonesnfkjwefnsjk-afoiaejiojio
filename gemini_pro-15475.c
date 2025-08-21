//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWERS 4

struct Question {
    char question[256];
    char answers[MAX_ANSWERS][256];
    int correctAnswer;
};

struct Exam {
    struct Question questions[MAX_QUESTIONS];
    int numQuestions;
    int score;
};

void loadQuestions(struct Exam *exam) {
    FILE *fp = fopen("questions.txt", "r");
    if (fp == NULL) {
        printf("Error opening questions file!\n");
        exit(1);
    }

    char line[256];
    while (fgets(line, sizeof(line), fp) != NULL) {
        struct Question question;
        sscanf(line, "%s %s %s %s %d", question.question, question.answers[0], question.answers[1], question.answers[2], &question.correctAnswer);
        exam->questions[exam->numQuestions++] = question;
    }

    fclose(fp);
}

void takeExam(struct Exam *exam) {
    int i;

    for (i = 0; i < exam->numQuestions; i++) {
        printf("%s\n", exam->questions[i].question);
        for (int j = 0; j < MAX_ANSWERS; j++) {
            printf("%d. %s\n", j + 1, exam->questions[i].answers[j]);
        }

        int answer;
        scanf("%d", &answer);

        if (answer == exam->questions[i].correctAnswer) {
            exam->score++;
        }
    }
}

void printResults(struct Exam *exam) {
    printf("Your score is %d out of %d\n", exam->score, exam->numQuestions);
}

int main() {
    srand(time(NULL));

    struct Exam exam;
    exam.numQuestions = 0;
    exam.score = 0;

    loadQuestions(&exam);
    takeExam(&exam);
    printResults(&exam);

    return 0;
}