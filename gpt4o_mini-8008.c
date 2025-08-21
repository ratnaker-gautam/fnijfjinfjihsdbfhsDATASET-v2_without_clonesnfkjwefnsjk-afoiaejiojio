//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTION_LENGTH 100
#define MAX_OPTIONS 4
#define MAX_NAME_LENGTH 50

typedef struct {
    char question[MAX_OPTION_LENGTH];
    char options[MAX_OPTIONS][MAX_OPTION_LENGTH];
    int correct_option; // Index of the correct option (0 to 3)
} Question;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
    int total_questions;
} User;

void clear_input_buffer() {
    while (getchar() != '\n');
}

void display_result(User user) {
    printf("\nExam Completed! Here are your results:\n");
    printf("Name: %s\n", user.name);
    printf("Score: %d/%d\n", user.score, user.total_questions);
}

void take_exam(Question *questions, int total_questions, User *user) {
    for (int i = 0; i < total_questions; i++) {
        printf("\nQuestion %d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("  %d. %s\n", j + 1, questions[i].options[j]);
        }

        int answer;
        printf("Your answer (1-%d): ", MAX_OPTIONS);
        while (1) {
            if (scanf("%d", &answer) == 1 && answer >= 1 && answer <= MAX_OPTIONS) {
                break;
            } else {
                printf("Invalid input. Please enter a number between 1 and %d: ", MAX_OPTIONS);
                clear_input_buffer();
            }
        }

        if (answer - 1 == questions[i].correct_option) {
            user->score++;
        }
    }
    display_result(*user);
}

void load_questions(Question *questions, int *total_questions) {
    // Loading questions manually for simplicity
    // In a real scenario, you could load from a file or a database
    *total_questions = 3; // Define the number of questions here

    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "Berlin");
    strcpy(questions[0].options[1], "Madrid");
    strcpy(questions[0].options[2], "Paris");
    strcpy(questions[0].options[3], "Lisbon");
    questions[0].correct_option = 2; // Paris

    strcpy(questions[1].question, "What is 2 + 2?");
    strcpy(questions[1].options[0], "3");
    strcpy(questions[1].options[1], "4");
    strcpy(questions[1].options[2], "5");
    strcpy(questions[1].options[3], "6");
    questions[1].correct_option = 1; // 4

    strcpy(questions[2].question, "What is the largest planet in our solar system?");
    strcpy(questions[2].options[0], "Earth");
    strcpy(questions[2].options[1], "Mars");
    strcpy(questions[2].options[2], "Jupiter");
    strcpy(questions[2].options[3], "Saturn");
    questions[2].correct_option = 2; // Jupiter
}

int main() {
    Question questions[MAX_QUESTIONS];
    User user = {"", 0, 0};
    int total_questions = 0;

    printf("Welcome to the Online Examination System!\n");
    printf("Enter your name: ");
    fgets(user.name, MAX_NAME_LENGTH, stdin);
    user.name[strcspn(user.name, "\n")] = 0; // Remove trailing newline

    load_questions(questions, &total_questions);
    user.total_questions = total_questions;

    take_exam(questions, total_questions, &user);

    return 0;
}