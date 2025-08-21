//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 5
#define MAX_LENGTH 100

typedef struct {
    char question[MAX_LENGTH];
    char options[MAX_OPTIONS][MAX_LENGTH];
    int correct_option; // zero indexed
} Question;

typedef struct {
    char name[MAX_LENGTH];
    int score;
} User;

void display_question(Question q) {
    printf("%s\n", q.question);
    for (int i = 0; i < MAX_OPTIONS; i++) {
        if (strlen(q.options[i]) > 0) {
            printf("%d. %s\n", i + 1, q.options[i]);
        }
    }
}

int get_user_answer() {
    int answer;
    printf("Enter the option number (1-%d): ", MAX_OPTIONS);
    scanf("%d", &answer);
    
    // Validate answer
    while (answer < 1 || answer > MAX_OPTIONS) {
        printf("Invalid option. Please enter a number between 1 and %d: ", MAX_OPTIONS);
        scanf("%d", &answer);
    }
    
    return answer - 1; // return zero indexed
}

void take_exam(User user, Question questions[], int question_count) {
    user.score = 0; // Reset score to zero
    printf("Starting the exam for %s...\n\n", user.name);
    
    for (int i = 0; i < question_count; i++) {
        display_question(questions[i]);
        int answer = get_user_answer();
        
        if (answer == questions[i].correct_option) {
            printf("Correct!\n\n");
            user.score++;
        } else {
            printf("Wrong! The correct answer was: %s\n\n", questions[i].options[questions[i].correct_option]);
        }
    }

    printf("Exam Finished! %s scored %d out of %d.\n", user.name, user.score, question_count);
}

void load_questions(Question questions[], int *question_count) {
    // Example questions for the exam
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "Berlin");
    strcpy(questions[0].options[1], "Madrid");
    strcpy(questions[0].options[2], "Paris");
    questions[0].correct_option = 2;

    strcpy(questions[1].question, "What is 2 + 2?");
    strcpy(questions[1].options[0], "3");
    strcpy(questions[1].options[1], "4");
    strcpy(questions[1].options[2], "5");
    questions[1].correct_option = 1;

    strcpy(questions[2].question, "Which planet is known as the Red Planet?");
    strcpy(questions[2].options[0], "Earth");
    strcpy(questions[2].options[1], "Mars");
    strcpy(questions[2].options[2], "Jupiter");
    questions[2].correct_option = 1;

    *question_count = 3; // Total number of questions loaded
}

int main() {
    User user;
    Question questions[MAX_QUESTIONS];
    int question_count;

    printf("Welcome to the Online Examination System!\n");
    printf("Enter your name: ");
    scanf("%s", user.name);

    load_questions(questions, &question_count);
    take_exam(user, questions, question_count);

    return 0;
}