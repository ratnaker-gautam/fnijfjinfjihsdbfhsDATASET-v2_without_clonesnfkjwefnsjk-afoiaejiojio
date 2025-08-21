//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_QUESTIONS 10
#define QUESTION_LENGTH 100

typedef struct {
    char username[30];
    char password[30];
} User;

typedef struct {
    char question[QUESTION_LENGTH];
    int answer;
} Question;

User users[MAX_USERS];
Question questions[MAX_QUESTIONS];
int userCount = 0;
int questionCount = 0;

int registerUser();
int loginUser();
void loadQuestions();
void quiz(int userIndex);
void displayResults(int score);

int main() {
    int choice;

    loadQuestions();

    do {
        printf("\n=== Online Examination System ===\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (registerUser()) {
                    printf("Registration successful!\n");
                } else {
                    printf("Registration failed. User limit reached.\n");
                }
                break;
            case 2:
                if (loginUser()) {
                    printf("Login successful! Good luck with the exam.\n");
                } else {
                    printf("Login failed.\n");
                }
                break;
            case 3:
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 3);

    return 0;
}

int registerUser() {
    if (userCount >= MAX_USERS) return 0;

    User newUser;
    printf("Enter username: ");
    scanf("%s", newUser.username);
    printf("Enter password: ");
    scanf("%s", newUser.password);

    users[userCount++] = newUser;
    return 1;
}

int loginUser() {
    char username[30], password[30];
    printf("Enter username: ");
    scanf("%s", username);
    printf("Enter password: ");
    scanf("%s", password);

    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0 &&
            strcmp(users[i].password, password) == 0) {
            quiz(i);
            return 1;
        }
    }
    return 0;
}

void loadQuestions() {
    strcpy(questions[0].question, "What is 5 + 3?");
    questions[0].answer = 8;
    strcpy(questions[1].question, "What is 12 - 5?");
    questions[1].answer = 7;
    strcpy(questions[2].question, "What is 6 * 7?");
    questions[2].answer = 42;
    strcpy(questions[3].question, "What is 21 / 3?");
    questions[3].answer = 7;
    strcpy(questions[4].question, "What is 15 % 4?");
    questions[4].answer = 3;
    strcpy(questions[5].question, "What is the square root of 16?");
    questions[5].answer = 4;
    strcpy(questions[6].question, "What is 9 + 10?");
    questions[6].answer = 19;
    strcpy(questions[7].question, "What is 3 ^ 3 (3 cubed)?");
    questions[7].answer = 27; // 3 * 3 * 3
    strcpy(questions[8].question, "What is 100 - 88?");
    questions[8].answer = 12;
    strcpy(questions[9].question, "What is 2 * (3 + 5)?");
    questions[9].answer = 16; // 2 * 8
    questionCount = 10;
}

void quiz(int userIndex) {
    int score = 0, userAnswer;

    for (int i = 0; i < questionCount; i++) {
        printf("%s\n", questions[i].question);
        printf("Your answer: ");
        scanf("%d", &userAnswer);

        if (userAnswer == questions[i].answer) {
            score++;
        }
    }

    displayResults(score);
}

void displayResults(int score) {
    printf("You scored %d out of %d.\n", score, MAX_QUESTIONS);
    float percentage = ((float)score / MAX_QUESTIONS) * 100;
    printf("Your percentage: %.2f%%\n", percentage);
}