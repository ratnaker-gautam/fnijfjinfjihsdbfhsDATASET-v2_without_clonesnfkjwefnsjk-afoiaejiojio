//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct Question {
    char question[100];
    char options[4][50];
    int correct_option;
};

struct Student {
    char name[50];
    int score;
};

struct Exam {
    struct Question questions[10];
    int num_questions;
    struct Student students[100];
    int num_students;
};

void generate_questions(struct Exam *exam) {
    // Generate 10 random questions
    for (int i = 0; i < 10; i++) {
        sprintf(exam->questions[i].question, "Question %d", i + 1);
        for (int j = 0; j < 4; j++) {
            sprintf(exam->questions[i].options[j], "Option %d", j + 1);
        }
        exam->questions[i].correct_option = rand() % 4;
    }
}

void generate_students(struct Exam *exam) {
    // Generate 100 random students
    for (int i = 0; i < 100; i++) {
        sprintf(exam->students[i].name, "Student %d", i + 1);
        exam->students[i].score = 0;
    }
}

void take_exam(struct Exam *exam) {
    // Allow students to take the exam
    for (int i = 0; i < exam->num_students; i++) {
        printf("Student %s, please answer the following questions:\n", exam->students[i].name);
        for (int j = 0; j < exam->num_questions; j++) {
            printf("%s\n", exam->questions[j].question);
            for (int k = 0; k < 4; k++) {
                printf("%s\n", exam->questions[j].options[k]);
            }
            int answer;
            printf("Enter your answer (1-4): ");
            scanf("%d", &answer);
            if (answer == exam->questions[j].correct_option) {
                exam->students[i].score++;
            }
        }
    }
}

void grade_exam(struct Exam *exam) {
    // Grade the exam
    for (int i = 0; i < exam->num_students; i++) {
        printf("Student %s scored %d out of %d\n", exam->students[i].name, exam->students[i].score, exam->num_questions);
    }
}

int main() {
    // Create an exam
    struct Exam exam;
    exam.num_questions = 10;
    exam.num_students = 100;

    // Generate questions and students
    generate_questions(&exam);
    generate_students(&exam);

    // Take the exam
    take_exam(&exam);

    // Grade the exam
    grade_exam(&exam);

    return 0;
}