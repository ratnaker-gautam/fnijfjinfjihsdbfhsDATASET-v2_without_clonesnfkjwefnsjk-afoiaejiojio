//Falcon2-11B DATASET v1.0 Category: Online Examination System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <unistd.h>
#include <signal.h>

// Define constants
#define MAX_TESTS 100
#define MAX_QUESTIONS 50
#define MAX_OPTIONS 4
#define MAX_TIMES 5
#define MAX_SCORE 100

typedef struct {
    char name[50];
    int score;
} Student;

typedef struct {
    char name[50];
    int question_num;
    char options[MAX_OPTIONS][50];
    char correct_option[50];
    int score;
} Question;

int main() {
    // Create an array of students
    Student students[MAX_TESTS];

    // Create an array of questions
    Question questions[MAX_QUESTIONS];

    // Initialize students array
    for (int i = 0; i < MAX_TESTS; i++) {
        students[i].name[0] = '\0';
        students[i].score = 0;
    }

    // Initialize questions array
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        questions[i].name[0] = '\0';
        questions[i].question_num = -1;
        questions[i].correct_option[0] = '\0';
        questions[i].score = 0;
    }

    // Add students to the array
    strcpy(students[0].name, "John Doe");
    students[0].score = 75;
    strcpy(students[1].name, "Jane Smith");
    students[1].score = 90;
    strcpy(students[2].name, "Mike Johnson");
    students[2].score = 85;

    // Add questions to the array
    strcpy(questions[0].name, "Question 1");
    questions[0].question_num = 1;
    strcpy(questions[0].correct_option, "Option 3");
    questions[0].score = 20;
    strcpy(questions[1].name, "Question 2");
    questions[1].question_num = 2;
    strcpy(questions[1].correct_option, "Option 1");
    questions[1].score = 30;
    strcpy(questions[2].name, "Question 3");
    questions[2].question_num = 3;
    strcpy(questions[2].correct_option, "Option 2");
    questions[2].score = 40;

    // Print the array of students
    printf("Students:\n");
    for (int i = 0; i < MAX_TESTS; i++) {
        printf("%s - %d\n", students[i].name, students[i].score);
    }

    // Print the array of questions
    printf("\nQuestions:\n");
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("%s - %d\n", questions[i].name, questions[i].score);
    }

    return 0;
}