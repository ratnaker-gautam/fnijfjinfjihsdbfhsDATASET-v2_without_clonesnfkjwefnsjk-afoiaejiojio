//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTION_LENGTH 100
#define MAX_USERS 50
#define MAX_USERNAME_LENGTH 30
#define MAX_PASSWORD_LENGTH 30

typedef struct {
    int id;
    char question[256];
    char options[4][MAX_OPTION_LENGTH];
    char answer;
} Question;

typedef struct {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} User;

Question questions[MAX_QUESTIONS];
User users[MAX_USERS];
int totalQuestions = 0;
int totalUsers = 0;

void initializeQuestions() {
    // Sample questions
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "A) Berlin");
    strcpy(questions[0].options[1], "B) London");
    strcpy(questions[0].options[2], "C) Paris");
    strcpy(questions[0].options[3], "D) Madrid");
    questions[0].answer = 'C';
    totalQuestions++;

    strcpy(questions[1].question, "What is 2 + 2?");
    strcpy(questions[1].options[0], "A) 3");
    strcpy(questions[1].options[1], "B) 4");
    strcpy(questions[1].options[2], "C) 5");
    strcpy(questions[1].options[3], "D) 6");
    questions[1].answer = 'B';
    totalQuestions++;
}

void addUser(const char *username, const char *password) {
    if (totalUsers < MAX_USERS) {
        strcpy(users[totalUsers].username, username);
        strcpy(users[totalUsers].password, password);
        totalUsers++;
    } else {
        printf("User limit reached.\n");
    }
}

int authenticateUser(const char *username, const char *password) {
    for (int i = 0; i < totalUsers; i++) {
        if (strcmp(users[i].username, username) == 0 && strcmp(users[i].password, password) == 0) {
            return 1; // User authenticated
        }
    }
    return 0; // Authentication failed
}

void startExam() {
    int score = 0;
    char answer;

    for (int i = 0; i < totalQuestions; i++) {
        printf("%d. %s\n", i + 1, questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("%s\n", questions[i].options[j]);
        }
        printf("Your answer: ");
        scanf(" %c", &answer);
        if (answer == questions[i].answer) {
            score++;
        }
    }
    printf("Your total score is: %d out of %d\n", score, totalQuestions);
}

int main() {
    int choice;
    char username[MAX_USERNAME_LENGTH], password[MAX_PASSWORD_LENGTH];

    initializeQuestions();

    while (1) {
        printf("Welcome to the Online Examination System\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter username: ");
                scanf("%s", username);
                printf("Enter password: ");
                scanf("%s", password);
                addUser(username, password);
                printf("User registered successfully!\n");
                break;
            case 2:
                printf("Enter username: ");
                scanf("%s", username);
                printf("Enter password: ");
                scanf("%s", password);
                if (authenticateUser(username, password)) {
                    printf("Login successful!\n");
                    startExam();
                } else {
                    printf("Login failed. Please check your username and password.\n");
                }
                break;
            case 3:
                printf("Exiting the system.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}