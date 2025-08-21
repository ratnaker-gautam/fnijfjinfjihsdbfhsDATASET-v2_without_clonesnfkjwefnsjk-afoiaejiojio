//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_ANSWERS 256
#define PASS_MARK 50

// Structure for a single question
typedef struct {
    char question[256];
    char options[MAX_OPTIONS][256];
    char answer[256];
} Question;

// Function to read questions from a text file
void readQuestions(Question questions[], int numQuestions, FILE *fp) {
    int i = 0;
    char line[256];

    while (fgets(line, sizeof(line), fp)!= NULL && i < numQuestions) {
        strcpy(questions[i].question, line);

        // Read options
        int j = 0;
        while (fgets(line, sizeof(line), fp)!= NULL && j < MAX_OPTIONS) {
            strcpy(questions[i].options[j], line);
            j++;
        }

        // Read answer
        fgets(line, sizeof(line), fp);
        strcpy(questions[i].answer, line);

        i++;
    }

    fclose(fp);
}

// Function to evaluate the answer
int evaluateAnswer(char answer[], char correctAnswer[]) {
    int len = strlen(answer);
    int correctLen = strlen(correctAnswer);

    // Remove leading/trailing spaces from the answer
    while (isspace(answer[0])) {
        memmove(answer, answer + 1, len);
        len--;
    }

    while (isspace(answer[len - 1])) {
        answer[len - 1] = '\0';
        len--;
    }

    // Convert both strings to uppercase for case-insensitive comparison
    for (int i = 0; i < len; i++) {
        answer[i] = toupper(answer[i]);
    }

    for (int i = 0; i < correctLen; i++) {
        correctAnswer[i] = toupper(correctAnswer[i]);
    }

    return (strcmp(answer, correctAnswer) == 0);
}

// Function to conduct the exam
void conductExam(Question questions[], int numQuestions) {
    int correctAnswers = 0;

    for (int i = 0; i < numQuestions; i++) {
        printf("%s\n", questions[i].question);

        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%c. %s\n", 'A' + j, questions[i].options[j]);
        }

        char answer[MAX_ANSWERS];
        fgets(answer, sizeof(answer), stdin);

        if (evaluateAnswer(answer, questions[i].answer)) {
            correctAnswers++;
        }
    }

    printf("You got %d out of %d questions correct.\n", correctAnswers, numQuestions);
}

int main() {
    FILE *fp;
    fp = fopen("questions.txt", "r");

    if (fp == NULL) {
        printf("Error: Could not open questions file.\n");
        exit(1);
    }

    Question questions[MAX_QUESTIONS];
    int numQuestions = 0;

    readQuestions(questions, MAX_QUESTIONS, fp);
    fclose(fp);

    conductExam(questions, numQuestions);

    return 0;
}