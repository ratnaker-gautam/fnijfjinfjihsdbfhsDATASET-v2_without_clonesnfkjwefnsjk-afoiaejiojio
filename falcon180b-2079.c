//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_CHOICES 10
#define MAX_ANSWERS 1000
#define PASSING_SCORE 70

typedef struct {
    char question[100];
    char choices[MAX_CHOICES][100];
    char answer[100];
    int score;
} Question;

void readQuestions(Question questions[]) {
    FILE *fp;
    char line[100];
    int i = 0;

    fp = fopen("questions.txt", "r");

    if (fp == NULL) {
        printf("Error: Cannot open questions file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        strcpy(questions[i].question, line);

        char choice[100];
        int j = 0;

        while (fgets(choice, sizeof(choice), fp)!= NULL) {
            if (j >= MAX_CHOICES) {
                printf("Error: Too many choices for question %d.\n", i + 1);
                exit(1);
            }
            strcpy(questions[i].choices[j], choice);
            j++;
        }

        if (j < 2) {
            printf("Error: Not enough choices for question %d.\n", i + 1);
            exit(1);
        }

        questions[i].score = rand() % 101;
        i++;
    }

    fclose(fp);
}

void takeExam(Question questions[], int numQuestions) {
    int i, j, k, correctAnswers = 0;

    for (i = 0; i < numQuestions; i++) {
        printf("\nQuestion %d: %s\n", i + 1, questions[i].question);

        for (j = 0; j < questions[i].score; j++) {
            printf("%d. %s\n", j + 1, questions[i].choices[j]);
        }

        scanf("%d", &k);

        if (k == questions[i].score) {
            correctAnswers++;
        }
    }

    printf("\nYou got %d out of %d correct answers.\n", correctAnswers, numQuestions * questions[0].score);

    if (correctAnswers >= numQuestions * PASSING_SCORE / 100) {
        printf("Congratulations! You passed the exam.\n");
    } else {
        printf("Sorry, you did not pass the exam.\n");
    }
}

int main() {
    Question questions[MAX_QUESTIONS];
    int numQuestions;

    readQuestions(questions);
    printf("Enter the number of questions you want to answer (1-%d): ", MAX_QUESTIONS);
    scanf("%d", &numQuestions);

    takeExam(questions, numQuestions);

    return 0;
}