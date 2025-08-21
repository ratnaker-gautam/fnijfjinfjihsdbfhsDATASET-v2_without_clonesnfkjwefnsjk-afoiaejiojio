//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_QUESTIONS 10
#define NUM_ANSWERS 4
#define NUM_STUDENTS 100
#define MAX_NAME_LENGTH 50

struct student {
    char name[MAX_NAME_LENGTH];
    int id;
    int score;
};

struct question {
    char question[100];
    char answer1[100];
    char answer2[100];
    char answer3[100];
    char answer4[100];
    char correct_answer;
};

struct student students[NUM_STUDENTS];
struct question questions[NUM_QUESTIONS];

void generate_questions() {
    int i;
    for (i = 0; i < NUM_QUESTIONS; i++) {
        questions[i].correct_answer = rand() % NUM_ANSWERS;
        strcpy(questions[i].answer1, "answer1");
        strcpy(questions[i].answer2, "answer2");
        strcpy(questions[i].answer3, "answer3");
        strcpy(questions[i].answer4, "answer4");
    }
}

void generate_students() {
    int i;
    for (i = 0; i < NUM_STUDENTS; i++) {
        sprintf(students[i].name, "student_%d", i);
        students[i].id = i;
        students[i].score = 0;
    }
}

void start_exam() {
    int i, j;
    srand(time(NULL));
    generate_questions();
    printf("Welcome to the exam!\n");
    printf("You have %d questions to answer.\n", NUM_QUESTIONS);
    printf("Each question has %d answers.\n", NUM_ANSWERS);
    printf("You have %d seconds to complete the exam.\n", 60);
    for (i = 0; i < NUM_QUESTIONS; i++) {
        printf("Question %d: %s\n", i+1, questions[i].question);
        for (j = 0; j < NUM_ANSWERS; j++) {
            printf("%c) %s\n", 'A'+j, questions[i].answer1);
        }
        printf("Enter your answer: ");
        char answer[100];
        scanf("%s", answer);
        if (answer[0] == questions[i].correct_answer + 'A') {
            printf("Correct!\n");
            students[0].score++;
        } else {
            printf("Incorrect.\n");
        }
    }
    printf("Exam complete!\n");
}

void print_scores() {
    int i;
    printf("Scores:\n");
    for (i = 0; i < NUM_STUDENTS; i++) {
        printf("Student %s: %d\n", students[i].name, students[i].score);
    }
}

int main() {
    generate_students();
    start_exam();
    print_scores();
    return 0;
}