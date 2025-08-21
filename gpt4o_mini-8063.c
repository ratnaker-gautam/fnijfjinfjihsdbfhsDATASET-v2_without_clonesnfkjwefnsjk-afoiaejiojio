//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_QUIZ_NAME 50
#define MAX_NAME_LENGTH 30

typedef struct {
    char question[256];
    char options[MAX_OPTIONS][256];
    int answer; // Index of the correct answer (0 - 3)
} Question;

typedef struct {
    char name[MAX_NAME_LENGTH];
    Question questions[MAX_QUESTIONS];
    int totalQuestions;
    int score;
} Quiz;

void displayMenu();
void createQuiz(Quiz *quiz);
void takeQuiz(Quiz quiz);
void viewScore(Quiz quiz);

int main() {
    Quiz quiz;
    int choice;

    while (1) {
        displayMenu();
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                createQuiz(&quiz);
                break;
            case 2:
                takeQuiz(quiz);
                break;
            case 3:
                viewScore(quiz);
                break;
            case 4:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}

void displayMenu() {
    printf("\n--- Online Examination System ---\n");
    printf("1. Create a Quiz\n");
    printf("2. Take a Quiz\n");
    printf("3. View Score\n");
    printf("4. Exit\n");
}

void createQuiz(Quiz *quiz) {
    printf("Enter the name of the quiz: ");
    getchar(); // Clear the newline character from the buffer
    fgets(quiz->name, MAX_QUIZ_NAME, stdin);
    quiz->name[strcspn(quiz->name, "\n")] = 0; // Remove trailing newline
    quiz->score = 0;
    quiz->totalQuestions = 0;

    printf("Enter the total number of questions (max %d): ", MAX_QUESTIONS);
    scanf("%d", &quiz->totalQuestions);
    
    if(quiz->totalQuestions > MAX_QUESTIONS) {
        printf("Cannot create more than %d questions.\n", MAX_QUESTIONS);
        quiz->totalQuestions = MAX_QUESTIONS;
    }

    for (int i = 0; i < quiz->totalQuestions; i++) {
        printf("Enter question %d: ", i + 1);
        getchar(); // Clear the newline character
        fgets(quiz->questions[i].question, 256, stdin);
        quiz->questions[i].question[strcspn(quiz->questions[i].question, "\n")] = 0; // Remove trailing newline

        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("Enter option %d: ", j + 1);
            fgets(quiz->questions[i].options[j], 256, stdin);
            quiz->questions[i].options[j][strcspn(quiz->questions[i].options[j], "\n")] = 0; // Remove trailing newline
        }

        printf("Enter the correct option number (1-4): ");
        int correctOption;
        scanf("%d", &correctOption);
        quiz->questions[i].answer = correctOption - 1; // Store as 0-indexed
    }

    printf("Quiz '%s' created successfully with %d questions.\n", quiz->name, quiz->totalQuestions);
}

void takeQuiz(Quiz quiz) {
    printf("Starting quiz: %s\n", quiz.name);
    for (int i = 0; i < quiz.totalQuestions; i++) {
        printf("\nQuestion %d: %s\n", i + 1, quiz.questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%d. %s\n", j + 1, quiz.questions[i].options[j]);
        }
        printf("Your answer (1-4): ");
        int userAnswer;
        scanf("%d", &userAnswer);

        if (userAnswer - 1 == quiz.questions[i].answer) {
            printf("Correct!\n");
            quiz.score++;
        } else {
            printf("Wrong! The correct answer is: %s\n", quiz.questions[i].options[quiz.questions[i].answer]);
        }
    }
    printf("\nQuiz finished! Your total score is: %d out of %d\n", quiz.score, quiz.totalQuestions);
}

void viewScore(Quiz quiz) {
    printf("Quiz Name: %s\n", quiz.name);
    printf("Total Questions: %d\n", quiz.totalQuestions);
    printf("Your Score: %d out of %d\n", quiz.score, quiz.totalQuestions);
}