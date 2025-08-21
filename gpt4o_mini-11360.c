//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_USERS 10
#define QUESTION_LENGTH 255
#define OPTION_LENGTH 100
#define NAME_LENGTH 50

typedef struct {
    char question[QUESTION_LENGTH];
    char options[MAX_OPTIONS][OPTION_LENGTH];
    int answer; // Index of the correct option
} Question;

typedef struct {
    char name[NAME_LENGTH];
    int score;
} User;

void printWelcomeMessage() {
    printf("****************** Online Examination System ******************\n");
    printf("Welcome to the Online Examination System!\n");
    printf("You will be presented with multiple choice questions.\n");
    printf("Select the correct option by entering the corresponding number.\n");
    printf("***************************************************************\n");
}

void createQuestions(Question *questions, int *totalQuestions) {
    *totalQuestions = 3; // For simplicity, we'll add 3 questions

    // Question 1
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "1. Berlin");
    strcpy(questions[0].options[1], "2. Madrid");
    strcpy(questions[0].options[2], "3. Paris");
    strcpy(questions[0].options[3], "4. Rome");
    questions[0].answer = 2; // Correct answer is Paris

    // Question 2
    strcpy(questions[1].question, "Which language is primarily used for web development?");
    strcpy(questions[1].options[0], "1. C");
    strcpy(questions[1].options[1], "2. Python");
    strcpy(questions[1].options[2], "3. HTML");
    strcpy(questions[1].options[3], "4. Java");
    questions[1].answer = 2; // Correct answer is HTML

    // Question 3
    strcpy(questions[2].question, "What is 2 + 2?");
    strcpy(questions[2].options[0], "1. 3");
    strcpy(questions[2].options[1], "2. 4");
    strcpy(questions[2].options[2], "3. 5");
    strcpy(questions[2].options[3], "4. 6");
    questions[2].answer = 1; // Correct answer is 4
}

void conductExam(Question *questions, int totalQuestions, User *user) {
    user->score = 0;
    for (int i = 0; i < totalQuestions; i++) {
        printf("\nQuestion %d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%s\n", questions[i].options[j]);
        }
        
        printf("Your answer (1-%d): ", MAX_OPTIONS);
        int answer;
        scanf("%d", &answer);

        if (answer - 1 == questions[i].answer) {
            printf("Correct!\n");
            user->score++;
        } else {
            printf("Wrong! The correct answer was: %s\n", questions[i].options[questions[i].answer]);
        }
    }
}

void displayResults(User *user, int totalQuestions) {
    printf("\nExam Completed!\n");
    printf("Name: %s\n", user->name);
    printf("Your Score: %d out of %d\n", user->score, totalQuestions);
}

int main() {
    Question questions[MAX_QUESTIONS];
    User user;
    int totalQuestions;

    printWelcomeMessage();
    printf("Enter your name: ");
    fgets(user.name, NAME_LENGTH, stdin);
    user.name[strcspn(user.name, "\n")] = 0; // Remove newline character at the end

    createQuestions(questions, &totalQuestions);
    conductExam(questions, totalQuestions, &user);
    displayResults(&user, totalQuestions);

    return 0;
}