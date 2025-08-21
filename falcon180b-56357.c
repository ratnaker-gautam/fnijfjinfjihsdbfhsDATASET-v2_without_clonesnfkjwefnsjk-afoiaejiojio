//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_CHOICES 5
#define MAX_ANSWERS 1000
#define MAX_STUDENTS 100

typedef struct {
    char question[100];
    char choices[MAX_CHOICES][100];
    int correctAnswer;
} Question;

typedef struct {
    int id;
    char name[50];
    int score;
} Student;

Question questions[MAX_QUESTIONS];
int numQuestions = 0;

void addQuestion(char* questionText, char* correctAnswer, char* choice1, char* choice2, char* choice3, char* choice4) {
    strncpy(questions[numQuestions].question, questionText, 100);
    strncpy(questions[numQuestions].choices[0], choice1, 100);
    strncpy(questions[numQuestions].choices[1], choice2, 100);
    strncpy(questions[numQuestions].choices[2], choice3, 100);
    strncpy(questions[numQuestions].choices[3], choice4, 100);
    questions[numQuestions].correctAnswer = atoi(correctAnswer);
    numQuestions++;
}

int main() {
    addQuestion("What is the capital of France?", "1", "Paris", "London", "Berlin", "Madrid");
    addQuestion("What is the largest ocean?", "2", "Atlantic", "Indian", "Arctic", "Southern");
    addQuestion("What is the tallest mountain in the world?", "3", "Mount Everest", "K2", "Kangchenjunga", "Makalu");

    int numStudents;
    scanf("%d", &numStudents);

    Student students[MAX_STUDENTS];

    for (int i = 0; i < numStudents; i++) {
        scanf("%d %s", &students[i].id, students[i].name);
    }

    int numCorrectAnswers = 0;

    for (int i = 0; i < numStudents; i++) {
        for (int j = 0; j < numQuestions; j++) {
            char answer[100];
            scanf("%s", answer);

            if (atoi(answer) == questions[j].correctAnswer) {
                numCorrectAnswers++;
            }
        }

        printf("Student %d (%s) got %d correct answers out of %d questions.\n", students[i].id, students[i].name, numCorrectAnswers, numQuestions);
        numCorrectAnswers = 0;
    }

    return 0;
}