//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_STUDENTS 100

struct Question {
    char question[256];
    char options[MAX_OPTIONS][64];
    int correct_option;
};

struct Student {
    char name[64];
    int score;
};

struct Exam {
    struct Question questions[MAX_QUESTIONS];
    int num_questions;
    struct Student students[MAX_STUDENTS];
    int num_students;
};

void add_question(struct Exam *exam) {
    char question[256];
    char options[MAX_OPTIONS][64];
    int correct_option;

    printf("Enter question: ");
    scanf("%s", question);

    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("Enter option %d: ", i + 1);
        scanf("%s", options[i]);
    }

    printf("Enter correct option (1-%d): ", MAX_OPTIONS);
    scanf("%d", &correct_option);

    strcpy(exam->questions[exam->num_questions].question, question);
    for (int i = 0; i < MAX_OPTIONS; i++) {
        strcpy(exam->questions[exam->num_questions].options[i], options[i]);
    }
    exam->questions[exam->num_questions].correct_option = correct_option;

    exam->num_questions++;
}

void add_student(struct Exam *exam) {
    char name[64];

    printf("Enter student name: ");
    scanf("%s", name);

    strcpy(exam->students[exam->num_students].name, name);
    exam->students[exam->num_students].score = 0;

    exam->num_students++;
}

void take_exam(struct Exam *exam) {
    int student_index;

    printf("Enter your student index: ");
    scanf("%d", &student_index);

    for (int i = 0; i < exam->num_questions; i++) {
        printf("%s\n", exam->questions[i].question);

        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%d. %s\n", j + 1, exam->questions[i].options[j]);
        }

        int answer;
        printf("Enter your answer (1-%d): ", MAX_OPTIONS);
        scanf("%d", &answer);

        if (answer == exam->questions[i].correct_option) {
            exam->students[student_index].score++;
        }
    }
}

void print_results(struct Exam *exam) {
    printf("Results:\n");

    for (int i = 0; i < exam->num_students; i++) {
        printf("%s: %d\n", exam->students[i].name, exam->students[i].score);
    }
}

int main() {
    struct Exam exam;

    exam.num_questions = 0;
    exam.num_students = 0;

    int choice;

    while (1) {
        printf("1. Add question\n");
        printf("2. Add student\n");
        printf("3. Take exam\n");
        printf("4. Print results\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_question(&exam);
                break;
            case 2:
                add_student(&exam);
                break;
            case 3:
                take_exam(&exam);
                break;
            case 4:
                print_results(&exam);
                break;
            case 5:
                exit(0);
        }
    }

    return 0;
}