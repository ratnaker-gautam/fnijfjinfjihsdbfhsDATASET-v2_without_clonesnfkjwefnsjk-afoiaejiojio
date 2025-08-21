//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_ANSWER_LENGTH 100

typedef struct {
    char question[256];
    char options[4][256];
    int correct_option; // 0-3
} Question;

typedef struct {
    char name[100];
    Question questions[MAX_QUESTIONS];
    int total_questions;
} Exam;

void create_exam(Exam *exam) {
    printf("Enter the name of the exam: ");
    fgets(exam->name, 100, stdin);
    exam->name[strcspn(exam->name, "\n")] = 0; // Remove newline character

    printf("Enter the number of questions (max %d): ", MAX_QUESTIONS);
    scanf("%d", &exam->total_questions);
    getchar(); // Clear newline

    for (int i = 0; i < exam->total_questions; i++) {
        printf("Enter question %d: ", i + 1);
        fgets(exam->questions[i].question, 256, stdin);
        exam->questions[i].question[strcspn(exam->questions[i].question, "\n")] = 0; // Remove newline

        for (int j = 0; j < 4; j++) {
            printf("Enter option %d: ", j + 1);
            fgets(exam->questions[i].options[j], 256, stdin);
            exam->questions[i].options[j][strcspn(exam->questions[i].options[j], "\n")] = 0; // Remove newline
        }

        printf("Enter the correct option (1-4): ");
        scanf("%d", &exam->questions[i].correct_option);
        exam->questions[i].correct_option--; // Convert to 0-indexed
        getchar(); // Clear newline
    }
}

void take_exam(Exam *exam) {
    int score = 0;

    printf("Starting exam: %s\n", exam->name);
    for (int i = 0; i < exam->total_questions; i++) {
        printf("\nQuestion %d: %s\n", i + 1, exam->questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("Option %d: %s\n", j + 1, exam->questions[i].options[j]);
        }

        int answer;
        printf("Your answer (1-4): ");
        scanf("%d", &answer);
        answer--; // Convert to 0-indexed

        if (answer == exam->questions[i].correct_option) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! Correct answer is option %d.\n", exam->questions[i].correct_option + 1);
        }
    }

    printf("\nYou scored %d out of %d.\n", score, exam->total_questions);
}

void display_exam(Exam *exam) {
    printf("\nExam Name: %s\n", exam->name);
    for (int i = 0; i < exam->total_questions; i++) {
        printf("\nQuestion %d: %s\n", i + 1, exam->questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("Option %d: %s\n", j + 1, exam->questions[i].options[j]);
        }
    }
}

int main() {
    Exam exam;
    int choice;
    
    while (1) {
        printf("\nOnline Examination System\n");
        printf("1. Create Exam\n");
        printf("2. Take Exam\n");
        printf("3. Display Exam\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline

        switch (choice) {
            case 1:
                create_exam(&exam);
                break;
            case 2:
                take_exam(&exam);
                break;
            case 3:
                display_exam(&exam);
                break;
            case 4:
                printf("Exiting the system.\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}