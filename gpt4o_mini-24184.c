//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_OPTION 4
#define MAX_USERS 5
#define MAX_LENGTH 100

typedef struct {
    char question[MAX_LENGTH];
    char options[MAX_OPTION][MAX_LENGTH];
    int answer; // option number starting from 0
} Question;

typedef struct {
    char username[MAX_LENGTH];
    int score;
} User;

void initializeQuestions(Question questions[]) {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "1. Berlin");
    strcpy(questions[0].options[1], "2. Madrid");
    strcpy(questions[0].options[2], "3. Paris");
    strcpy(questions[0].options[3], "4. Rome");
    questions[0].answer = 2;

    strcpy(questions[1].question, "Which is the largest planet in the Solar System?");
    strcpy(questions[1].options[0], "1. Earth");
    strcpy(questions[1].options[1], "2. Mars");
    strcpy(questions[1].options[2], "3. Jupiter");
    strcpy(questions[1].options[3], "4. Saturn");
    questions[1].answer = 2;

    // You can add more questions as desired
}

void displayQuestion(Question question) {
    printf("%s\n", question.question);
    for (int i = 0; i < MAX_OPTION; i++) {
        printf("%s\n", question.options[i]);
    }
}

int askQuestion(Question question) {
    displayQuestion(question);
    int userAnswer;
    printf("Your answer (1-4): ");
    scanf("%d", &userAnswer);
    return userAnswer - 1; // Convert to 0 based index
}

void calculateStatistics(User users[], int userCount) {
    printf("\nStatistics:\n");
    for (int i = 0; i < userCount; i++) {
        printf("User: %s, Score: %d\n", users[i].username, users[i].score);
    }
}

int main() {
    Question questions[MAX_QUESTIONS];
    User users[MAX_USERS];
    int userCount = 0;

    initializeQuestions(questions);

    while (userCount < MAX_USERS) {
        User currentUser;
        printf("Enter your username: ");
        scanf("%s", currentUser.username);
        
        // If username already exists, alert and skip
        for (int i = 0; i < userCount; i++) {
            if (strcmp(users[i].username, currentUser.username) == 0) {
                printf("Username already taken. Please try again.\n");
                continue;
            }
        }

        currentUser.score = 0;

        printf("Welcome, %s! Let's begin the exam.\n", currentUser.username);

        for (int i = 0; i < 2; i++) { // Limiting to 2 questions for brevity
            int userAnswer = askQuestion(questions[i]);
            if (userAnswer == questions[i].answer) {
                printf("Correct!\n");
                currentUser.score++;
            } else {
                printf("Wrong! The correct answer was: %s\n", questions[i].options[questions[i].answer]);
            }
        }

        users[userCount] = currentUser; // Store user result
        userCount++;

        char choice;
        printf("Do you want to add another user? (y/n): ");
        scanf(" %c", &choice);
        if (choice != 'y') {
            break;
        }
    }

    calculateStatistics(users, userCount);
    
    return 0;
}