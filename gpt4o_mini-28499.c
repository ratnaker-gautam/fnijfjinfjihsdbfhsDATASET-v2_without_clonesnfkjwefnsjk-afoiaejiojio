//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_OPTION_LENGTH 50

typedef struct {
    char question[256];
    char options[4][MAX_OPTION_LENGTH];
    int correct_option;
} Question;

typedef struct {
    Question questions[MAX_QUESTIONS];
    int total_questions;
} Exam;

void initialize_exam(Exam *exam) {
    exam->total_questions = 0;
}

void add_question(Exam *exam, const char *question, const char *opt1, const char *opt2,
                  const char *opt3, const char *opt4, int correct) {
    if (exam->total_questions < MAX_QUESTIONS) {
        strcpy(exam->questions[exam->total_questions].question, question);
        strcpy(exam->questions[exam->total_questions].options[0], opt1);
        strcpy(exam->questions[exam->total_questions].options[1], opt2);
        strcpy(exam->questions[exam->total_questions].options[2], opt3);
        strcpy(exam->questions[exam->total_questions].options[3], opt4);
        exam->questions[exam->total_questions].correct_option = correct - 1;
        exam->total_questions++;
    } else {
        printf("Cannot add more questions, limit reached!\n");
    }
}

void take_exam(Exam *exam) {
    int score = 0;
    int answer;

    printf("\nStarting the exam...\n");
    for (int i = 0; i < exam->total_questions; i++) {
        printf("Q%d: %s\n", i + 1, exam->questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("   %d) %s\n", j + 1, exam->questions[i].options[j]);
        }
        printf("Your answer (1-4): ");
        scanf("%d", &answer);

        if (answer - 1 == exam->questions[i].correct_option) {
            score++;
        }
    }
    printf("Your score: %d/%d\n", score, exam->total_questions);
}

void display_questions(Exam *exam) {
    printf("\nQuestions in the Exam:\n");
    for (int i = 0; i < exam->total_questions; i++) {
        printf("Q%d: %s\n", i + 1, exam->questions[i].question);
    }
}

int main() {
    Exam exam;
    initialize_exam(&exam);

    // Adding questions to the exam
    add_question(&exam, "What is the capital of France?", "Berlin", "Madrid", "Paris", "Rome", 3);
    add_question(&exam, "What is 2 + 2?", "3", "4", "5", "6", 2);
    add_question(&exam, "What is the largest ocean?", "Atlantic", "Indian", "Arctic", "Pacific", 4);
    add_question(&exam, "Which planet is known as the Red Planet?", "Earth", "Mars", "Jupiter", "Venus", 2);
    add_question(&exam, "Who wrote 'Hamlet'?", "Mark Twain", "Shakespeare", "Hemingway", "Dickens", 2);
    
    int choice;
    while (1) {
        printf("\nOnline Examination System\n");
        printf("1. Take Exam\n");
        printf("2. Display Questions\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                take_exam(&exam);
                break;
            case 2:
                display_questions(&exam);
                break;
            case 3:
                printf("Exiting the system. Thank you!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    }

    return 0;
}