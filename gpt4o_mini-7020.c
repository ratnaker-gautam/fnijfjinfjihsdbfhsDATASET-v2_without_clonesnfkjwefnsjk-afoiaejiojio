//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_QUIZZES 10

typedef struct {
    char question[256];
    char options[MAX_OPTIONS][100];
    int answer; // 0-based index of the correct answer
} Question;

typedef struct {
    char title[100];
    Question questions[MAX_QUESTIONS];
    int question_count;
} Quiz;

Quiz quizzes[MAX_QUIZZES];
int quiz_count = 0;

void create_quiz() {
    if (quiz_count >= MAX_QUIZZES) {
        printf("Maximum quiz limit reached!\n");
        return;
    }

    Quiz new_quiz;
    printf("Enter quiz title: ");
    getchar(); // Clear newline from buffer
    fgets(new_quiz.title, sizeof(new_quiz.title), stdin);
    new_quiz.title[strcspn(new_quiz.title, "\n")] = 0; // Remove newline

    printf("Enter number of questions: ");
    scanf("%d", &new_quiz.question_count);
    if (new_quiz.question_count > MAX_QUESTIONS) {
        printf("Too many questions! Resetting to max allowed.\n");
        new_quiz.question_count = MAX_QUESTIONS;
    }

    for (int i = 0; i < new_quiz.question_count; i++) {
        printf("Enter question %d: ", i + 1);
        getchar(); // Clear newline from buffer
        fgets(new_quiz.questions[i].question, sizeof(new_quiz.questions[i].question), stdin);
        new_quiz.questions[i].question[strcspn(new_quiz.questions[i].question, "\n")] = 0; // Remove newline

        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("Enter option %d: ", j + 1);
            fgets(new_quiz.questions[i].options[j], sizeof(new_quiz.questions[i].options[j]), stdin);
            new_quiz.questions[i].options[j][strcspn(new_quiz.questions[i].options[j], "\n")] = 0; // Remove newline
        }

        printf("Enter the correct answer (1-%d): ", MAX_OPTIONS);
        scanf("%d", &new_quiz.questions[i].answer);
        new_quiz.questions[i].answer--; // 0-based index
    }

    quizzes[quiz_count++] = new_quiz;
    printf("Quiz '%s' created successfully!\n", new_quiz.title);
}

void take_quiz() {
    printf("Select a quiz to take:\n");
    for (int i = 0; i < quiz_count; i++) {
        printf("%d. %s\n", i + 1, quizzes[i].title);
    }

    int quiz_choice;
    printf("Enter quiz number: ");
    scanf("%d", &quiz_choice);
    quiz_choice--; // Adjust index

    if (quiz_choice < 0 || quiz_choice >= quiz_count) {
        printf("Invalid quiz selection.\n");
        return;
    }

    Quiz selected_quiz = quizzes[quiz_choice];
    int score = 0;

    for (int i = 0; i < selected_quiz.question_count; i++) {
        printf("\nQuestion %d: %s\n", i + 1, selected_quiz.questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("  %d. %s\n", j + 1, selected_quiz.questions[i].options[j]);
        }

        int answer;
        printf("Your answer (1-%d): ", MAX_OPTIONS);
        scanf("%d", &answer);
        answer--; // Adjust index

        if (answer == selected_quiz.questions[i].answer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer was: %s\n", selected_quiz.questions[i].options[selected_quiz.questions[i].answer]);
        }
    }

    printf("\nYour final score: %d out of %d\n", score, selected_quiz.question_count);
}

void view_quizzes() {
    printf("Available Quizzes:\n");
    for (int i = 0; i < quiz_count; i++) {
        printf("%d. %s\n", i + 1, quizzes[i].title);
    }
}

int main() {
    int choice;
    do {
        printf("\n===== Online Examination System =====\n");
        printf("1. Create Quiz\n");
        printf("2. Take Quiz\n");
        printf("3. View Quizzes\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                create_quiz();
                break;
            case 2:
                take_quiz();
                break;
            case 3:
                view_quizzes();
                break;
            case 4:
                printf("Exiting the system. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}