//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define MAX_OPTION_LENGTH 50
#define MAX_NAME_LENGTH 100

typedef struct {
    char question[256];
    char options[4][MAX_OPTION_LENGTH];
    int answer; // store correct option (0 to 3)
} Question;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} User;

void displayWelcomeMessage() {
    printf("Welcome to the Online Examination System!\n\n");
    printf("Are you ready to challenge your knowledge? Don't worry! I will ensure you are thoroughly tested.\n");
}

void readQuestions(Question *q) {
    // In a real-world application, this could come from a database or a file.
    strcpy(q[0].question, "What is the capital of France?");
    strcpy(q[0].options[0], "Berlin");
    strcpy(q[0].options[1], "Madrid");
    strcpy(q[0].options[2], "Paris");
    strcpy(q[0].options[3], "Rome");
    q[0].answer = 2; // Correct answer is option 2 (Paris)

    strcpy(q[1].question, "Which planet is known as the Red Planet?");
    strcpy(q[1].options[0], "Earth");
    strcpy(q[1].options[1], "Mars");
    strcpy(q[1].options[2], "Jupiter");
    strcpy(q[1].options[3], "Saturn");
    q[1].answer = 1; // Correct answer is option 1 (Mars)

    // More questions can be added here

    // For simplicity, we will only add 2 questions for this example.
}

void administerExam(Question *q, int numQuestions, User *user) {
    printf("\nLet's start the examination, %s. You will be asked a total of %d questions.\n", user->name, numQuestions);
    user->score = 0;

    for (int i = 0; i < numQuestions; i++) {
        printf("\nQuestion %d: %s\n", i + 1, q[i].question);
        for (int j = 0; j < 4; j++) {
            printf("%d. %s\n", j + 1, q[i].options[j]);
        }
        
        int userAnswer;
        printf("Your answer (1-4): ");
        scanf("%d", &userAnswer);

        // Input validation
        if (userAnswer < 1 || userAnswer > 4) {
            printf("Invalid input! Please enter a number between 1 and 4.\n");
            i--; // Retry the same question
            continue;
        }

        if (userAnswer - 1 == q[i].answer) {
            printf("Correct answer!\n");
            user->score++;
        } else {
            printf("Wrong answer! The correct answer was: %s\n", q[i].options[q[i].answer]);
        }
    }
}

void displayResults(User *user) {
    printf("\nExamination completed! %s, you scored %d out of %d.\n", user->name, user->score, MAX_QUESTIONS);
}

int main() {
    int numQuestions = 2; // Limit questions for a demo
    Question questions[MAX_QUESTIONS];
    User currentUser;

    displayWelcomeMessage();
    
    // User input for name (to make it personal, paranoid idea: to keep track...)
    printf("Enter your name for scoring purposes: ");
    fgets(currentUser.name, MAX_NAME_LENGTH, stdin);
    currentUser.name[strcspn(currentUser.name, "\n")] = 0; // Remove newline character

    readQuestions(questions);
    
    administerExam(questions, numQuestions, &currentUser);
    
    displayResults(&currentUser);

    // This could be the moment we send hidden scores to... well, who knows?
    printf("Your score is being reported securely.\n");
    
    return 0;
}