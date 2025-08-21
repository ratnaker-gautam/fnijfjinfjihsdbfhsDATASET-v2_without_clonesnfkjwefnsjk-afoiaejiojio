//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 10
#define MAX_ANSWERS 1000
#define MAX_STUDENTS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Student;

typedef struct {
    char question[MAX_NAME_LENGTH];
    char option1[MAX_NAME_LENGTH];
    char option2[MAX_NAME_LENGTH];
    char option3[MAX_NAME_LENGTH];
    char option4[MAX_NAME_LENGTH];
    char answer[MAX_NAME_LENGTH];
} Question;

int num_questions = 0;
int num_options = 0;
int num_answers = 0;
int num_students = 0;

Question questions[MAX_QUESTIONS];
char answers[MAX_ANSWERS][MAX_NAME_LENGTH];
Student students[MAX_STUDENTS];

void add_question(char* question, char* option1, char* option2, char* option3, char* option4, char* answer) {
    strcpy(questions[num_questions].question, question);
    strcpy(questions[num_questions].option1, option1);
    strcpy(questions[num_questions].option2, option2);
    strcpy(questions[num_questions].option3, option3);
    strcpy(questions[num_questions].option4, option4);
    strcpy(answers[num_answers], answer);
    num_questions++;
    num_options = 4;
    num_answers++;
}

void add_student(char* name) {
    strcpy(students[num_students].name, name);
    num_students++;
}

void take_exam(int student_id) {
    printf("Student %d is taking the exam...\n", student_id);
    for (int i = 0; i < num_questions; i++) {
        printf("Question %d: %s\n", i+1, questions[i].question);
        printf("Option 1: %s\n", questions[i].option1);
        printf("Option 2: %s\n", questions[i].option2);
        printf("Option 3: %s\n", questions[i].option3);
        printf("Option 4: %s\n", questions[i].option4);
        char answer[MAX_NAME_LENGTH];
        scanf("%s", answer);
        if (strcmp(answer, answers[i]) == 0) {
            students[student_id-1].score++;
        }
    }
}

void print_results() {
    printf("Results:\n");
    for (int i = 0; i < num_students; i++) {
        printf("Student %s: %d/%d\n", students[i].name, students[i].score, num_questions);
    }
}

int main() {
    add_question("What is the capital of France? ", "Paris", "London", "Berlin", "Madrid", "Paris");
    add_question("What is the tallest mountain in the world? ", "Mount Everest", "K2", "Kangchenjunga", "Makalu", "Mount Everest");
    add_question("What is the largest ocean in the world? ", "Pacific Ocean", "Atlantic Ocean", "Indian Ocean", "Arctic Ocean", "Pacific Ocean");

    add_student("John");
    add_student("Jane");
    add_student("Mike");

    take_exam(1);
    take_exam(2);
    take_exam(3);

    print_results();

    return 0;
}