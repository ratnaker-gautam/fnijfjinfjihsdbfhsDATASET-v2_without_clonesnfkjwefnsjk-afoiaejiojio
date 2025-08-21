//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Question {
    char question[100];
    char options[4][50];
    int correct_option;
};

struct Exam {
    struct Question questions[10];
    int num_questions;
    int total_marks;
};

struct Student {
    char name[50];
    int marks;
};

void create_exam(struct Exam *exam) {
    strcpy(exam->questions[0].question, "What is the capital of India?");
    strcpy(exam->questions[0].options[0], "Mumbai");
    strcpy(exam->questions[0].options[1], "Delhi");
    strcpy(exam->questions[0].options[2], "Chennai");
    strcpy(exam->questions[0].options[3], "Kolkata");
    exam->questions[0].correct_option = 1;

    strcpy(exam->questions[1].question, "Who is the Prime Minister of India?");
    strcpy(exam->questions[1].options[0], "Narendra Modi");
    strcpy(exam->questions[1].options[1], "Rahul Gandhi");
    strcpy(exam->questions[1].options[2], "Arvind Kejriwal");
    strcpy(exam->questions[1].options[3], "Mamata Banerjee");
    exam->questions[1].correct_option = 0;

    strcpy(exam->questions[2].question, "What is the currency of India?");
    strcpy(exam->questions[2].options[0], "Rupee");
    strcpy(exam->questions[2].options[1], "Dollar");
    strcpy(exam->questions[2].options[2], "Euro");
    strcpy(exam->questions[2].options[3], "Pound");
    exam->questions[2].correct_option = 0;

    exam->num_questions = 3;
    exam->total_marks = 3;
}

void take_exam(struct Exam *exam, struct Student *student) {
    int i;
    int score = 0;

    for (i = 0; i < exam->num_questions; i++) {
        printf("%s\n", exam->questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("%d. %s\n", j + 1, exam->questions[i].options[j]);
        }

        int choice;
        scanf("%d", &choice);

        if (choice == exam->questions[i].correct_option) {
            score++;
        }
    }

    student->marks = score;
}

void print_results(struct Exam *exam, struct Student *student) {
    printf("Name: %s\n", student->name);
    printf("Marks: %d/%d\n", student->marks, exam->total_marks);
}

int main() {
    struct Exam exam;
    create_exam(&exam);

    struct Student student;
    printf("Enter your name: ");
    scanf("%s", student.name);

    take_exam(&exam, &student);

    print_results(&exam, &student);

    return 0;
}