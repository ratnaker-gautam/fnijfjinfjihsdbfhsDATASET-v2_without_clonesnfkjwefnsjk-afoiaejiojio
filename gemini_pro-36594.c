//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of questions in the exam
#define MAX_QUESTIONS 100

// Define the maximum length of a question
#define MAX_QUESTION_LENGTH 256

// Define the maximum number of choices per question
#define MAX_CHOICES 4

// Define the structure of a question
typedef struct question {
    char question[MAX_QUESTION_LENGTH];
    char choices[MAX_CHOICES][MAX_QUESTION_LENGTH];
    int correct_answer;
} question_t;

// Define the structure of an exam
typedef struct exam {
    int num_questions;
    question_t questions[MAX_QUESTIONS];
} exam_t;

// Create a new exam
exam_t *new_exam() {
    exam_t *exam = malloc(sizeof(exam_t));
    if (exam == NULL) {
        return NULL;
    }

    exam->num_questions = 0;

    return exam;
}

// Add a question to an exam
void add_question(exam_t *exam, question_t question) {
    if (exam->num_questions >= MAX_QUESTIONS) {
        return;
    }

    exam->questions[exam->num_questions++] = question;
}

// Print an exam to the console
void print_exam(exam_t *exam) {
    for (int i = 0; i < exam->num_questions; i++) {
        printf("%d. %s\n", i + 1, exam->questions[i].question);
        for (int j = 0; j < MAX_CHOICES; j++) {
            printf("    %d. %s\n", j + 1, exam->questions[i].choices[j]);
        }
    }
}

// Grade an exam
int grade_exam(exam_t *exam, int *answers) {
    int score = 0;
    for (int i = 0; i < exam->num_questions; i++) {
        if (answers[i] == exam->questions[i].correct_answer) {
            score++;
        }
    }

    return score;
}

// Free the memory allocated for an exam
void free_exam(exam_t *exam) {
    free(exam);
}

// Main function
int main() {
    // Create a new exam
    exam_t *exam = new_exam();

    // Add some questions to the exam
    question_t question1 = {
        .question = "What is the capital of France?",
        .choices = {
            "Paris",
            "London",
            "Rome",
            "Madrid"
        },
        .correct_answer = 0
    };
    add_question(exam, question1);

    question_t question2 = {
        .question = "What is the largest ocean in the world?",
        .choices = {
            "Pacific Ocean",
            "Atlantic Ocean",
            "Indian Ocean",
            "Arctic Ocean"
        },
        .correct_answer = 0
    };
    add_question(exam, question2);

    // Print the exam to the console
    print_exam(exam);

    // Get the answers from the user
    int answers[MAX_QUESTIONS];
    for (int i = 0; i < exam->num_questions; i++) {
        printf("Enter your answer for question %d: ", i + 1);
        scanf("%d", &answers[i]);
    }

    // Grade the exam
    int score = grade_exam(exam, answers);

    // Print the score
    printf("Your score is %d out of %d\n", score, exam->num_questions);

    // Free the memory allocated for the exam
    free_exam(exam);

    return 0;
}