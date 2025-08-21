//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 5
#define MAX_LENGTH 256

typedef struct {
    char question[MAX_LENGTH];
    char options[MAX_OPTIONS][MAX_LENGTH];
    int answer;  // Index of the correct option
} Question;

typedef struct {
    char name[MAX_LENGTH];
    Question questions[MAX_QUESTIONS];
    int total_questions;
} Examination;

void add_question(Examination *exam, const char *question_text, const char options[MAX_OPTIONS][MAX_LENGTH], int correct_option) {
    if (exam->total_questions < MAX_QUESTIONS) {
        strcpy(exam->questions[exam->total_questions].question, question_text);
        for (int i = 0; i < MAX_OPTIONS; i++) {
            strcpy(exam->questions[exam->total_questions].options[i], options[i]);
        }
        exam->questions[exam->total_questions].answer = correct_option;
        exam->total_questions++;
    } else {
        printf("Error: Maximum number of questions reached!\n");
    }
}

void conduct_exam(Examination *exam) {
    int score = 0;
    for (int i = 0; i < exam->total_questions; i++) {
        printf("Question %d: %s\n", i + 1, exam->questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%d. %s\n", j + 1, exam->questions[i].options[j]);
        }
        int user_answer;
        printf("Your answer (1-%d): ", MAX_OPTIONS);
        scanf("%d", &user_answer);
        
        if (user_answer - 1 == exam->questions[i].answer) {
            score++;
        }
    }
    printf("Exam finished! Your score: %d out of %d\n", score, exam->total_questions);
}

void display_menu() {
    printf("\n----- Online Examination System -----\n");
    printf("1. Conduct Exam\n");
    printf("2. Exit\n");
    printf("------------------------------------\n");
}

int main() {
    Examination exam = {{0}, {0}, 0};  // Initializing examination with defaults
    strcpy(exam.name, "Sample Exam");

    // Sample questions
    char options1[MAX_OPTIONS][MAX_LENGTH] = {"Option A", "Option B", "Option C", "Option D", "Option E"};
    add_question(&exam, "What is 2 + 2?", options1, 1);

    char options2[MAX_OPTIONS][MAX_LENGTH] = {"Earth", "Mars", "Jupiter", "Venus", "Saturn"};
    add_question(&exam, "Which planet is known as the Red Planet?", options2, 1);

    char options3[MAX_OPTIONS][MAX_LENGTH] = {"H2O", "CO2", "O2", "N2", "He"};
    add_question(&exam, "What is the chemical formula for water?", options3, 0);

    int choice;
    while (1) {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                conduct_exam(&exam);
                break;
            case 2:
                printf("Exiting the examination system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}