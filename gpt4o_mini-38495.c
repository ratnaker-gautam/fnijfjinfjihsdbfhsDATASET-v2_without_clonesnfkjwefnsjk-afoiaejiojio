//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_LENGTH 100

typedef struct {
    char question[MAX_LENGTH];
    char options[MAX_OPTIONS][MAX_LENGTH];
    int answer; // index of the correct answer
} Question;

typedef struct {
    Question questions[MAX_QUESTIONS];
    int question_count;
} Exam;

void addQuestion(Exam *exam, const char *question, const char options[][MAX_LENGTH], int correct_answer) {
    if (exam->question_count < MAX_QUESTIONS) {
        strcpy(exam->questions[exam->question_count].question, question);
        for (int i = 0; i < MAX_OPTIONS; i++) {
            strcpy(exam->questions[exam->question_count].options[i], options[i]);
        }
        exam->questions[exam->question_count].answer = correct_answer;
        exam->question_count++;
    } else {
        printf("Max questions reached.\n");
    }
}

void takeExam(const Exam *exam) {
    int score = 0;
    int user_answer;
    printf("Welcome to the Online Examination System!\n");
    for (int i = 0; i < exam->question_count; i++) {
        printf("\nQuestion %d: %s\n", i + 1, exam->questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%d. %s\n", j + 1, exam->questions[i].options[j]);
        }
        printf("Your answer (1-%d): ", MAX_OPTIONS);
        scanf("%d", &user_answer);
        if (user_answer - 1 == exam->questions[i].answer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect! The correct answer was: %s\n", exam->questions[i].options[exam->questions[i].answer]);
        }
    }
    printf("\nYour total score: %d out of %d\n", score, exam->question_count);
}

void displayMenu() {
    printf("\n--- Online Examination System ---\n");
    printf("1. Take Exam\n");
    printf("2. Exit\n");
}

int main() {
    Exam exam;
    exam.question_count = 0;

    // Adding questions to the exam
    const char options1[MAX_OPTIONS][MAX_LENGTH] = {"Option A", "Option B", "Option C", "Option D"};
    addQuestion(&exam, "What is the capital of France?", options1, 0);

    const char options2[MAX_OPTIONS][MAX_LENGTH] = {"1", "2", "3", "4"};
    addQuestion(&exam, "What is 2 + 2?", options2, 1);

    const char options3[MAX_OPTIONS][MAX_LENGTH] = {"Python", "Java", "C", "JavaScript"};
    addQuestion(&exam, "Which language is primarily for web development?", options3, 3);

    int choice;
    do {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                takeExam(&exam);
                break;
            case 2:
                printf("Exiting the system. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Try again.\n");
        }
    } while (choice != 2);

    return 0;
}