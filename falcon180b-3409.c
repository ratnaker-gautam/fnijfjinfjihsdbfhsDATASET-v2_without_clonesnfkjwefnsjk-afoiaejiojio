//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_STUDENTS 50

typedef struct {
    char question[100];
    char option1[50];
    char option2[50];
    char option3[50];
    char option4[50];
    char answer[2];
} Question;

typedef struct {
    char name[50];
    int score;
} Student;

Question questions[MAX_QUESTIONS];
Student students[MAX_STUDENTS];

void generateRandomString(char* str, int length) {
    for (int i = 0; i < length; i++) {
        str[i] = rand() % 26 + 'a';
    }
    str[length] = '\0';
}

void generateQuestions() {
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        generateRandomString(questions[i].question, rand() % 100 + 1);
        generateRandomString(questions[i].option1, rand() % 50 + 1);
        generateRandomString(questions[i].option2, rand() % 50 + 1);
        generateRandomString(questions[i].option3, rand() % 50 + 1);
        generateRandomString(questions[i].option4, rand() % 50 + 1);
        questions[i].answer[0] = rand() % 4 + 'a';
        questions[i].answer[1] = '\0';
    }
}

void generateStudents() {
    for (int i = 0; i < MAX_STUDENTS; i++) {
        generateRandomString(students[i].name, rand() % 50 + 1);
        students[i].score = 0;
    }
}

void displayQuestion(int index) {
    printf("Question %d: %s\n", index + 1, questions[index].question);
    printf("A. %s\n", questions[index].option1);
    printf("B. %s\n", questions[index].option2);
    printf("C. %s\n", questions[index].option3);
    printf("D. %s\n", questions[index].option4);
}

void evaluateAnswer(int index, char answer) {
    if (answer == questions[index].answer[0]) {
        printf("Correct!\n");
        students[0].score++;
    } else {
        printf("Incorrect.\n");
    }
}

int main() {
    srand(time(NULL));
    generateQuestions();
    generateStudents();

    int numQuestions = rand() % MAX_QUESTIONS + 1;
    printf("Online Examination System\n");
    printf("=========================\n");
    printf("Number of questions: %d\n", numQuestions);

    for (int i = 0; i < numQuestions; i++) {
        displayQuestion(i);
        char answer;
        scanf(" %c", &answer);
        evaluateAnswer(i, answer);
    }

    printf("Your score: %d out of %d\n", students[0].score, numQuestions);

    return 0;
}