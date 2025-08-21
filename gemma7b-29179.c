//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10

typedef struct Question {
    char question[256];
    char answer[256];
    int marks;
} Question;

Question questions[MAX_QUESTIONS];

void createQuestions() {
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        questions[i].marks = 0;
        questions[i].question[0] = '\0';
        questions[i].answer[0] = '\0';
    }
}

void addQuestion(char *question, char *answer, int marks) {
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        if (questions[i].question[0] == '\0') {
            strcpy(questions[i].question, question);
            strcpy(questions[i].answer, answer);
            questions[i].marks = marks;
            return;
        }
    }
    printf("Error: Maximum number of questions reached.\n");
}

void displayQuestions() {
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        if (questions[i].question[0] != '\0') {
            printf("Question: %s\n", questions[i].question);
            printf("Answer: %s\n", questions[i].answer);
            printf("Marks: %d\n", questions[i].marks);
            printf("\n");
        }
    }
}

int main() {
    createQuestions();
    addQuestion("What is the meaning of the word 'entrepreneur'?", "Someone who starts and manages their own business", 5);
    addQuestion("Which planet is the largest?", "Jupiter", 3);
    addQuestion("What is the capital of France?", "Paris", 4);

    displayQuestions();

    return 0;
}