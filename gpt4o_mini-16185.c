//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_USERS 100
#define MAX_QUESTIONS 50
#define MAX_OPTIONS 5
#define USERNAME_LEN 30
#define PASSWORD_LEN 30
#define QUESTION_LEN 100
#define OPTION_LEN 50

typedef struct {
    char question[QUESTION_LEN];
    char options[MAX_OPTIONS][OPTION_LEN];
    int answerIndex; // correct answer index
} Question;

typedef struct {
    char username[USERNAME_LEN];
    char password[PASSWORD_LEN];
} User;

User users[MAX_USERS];
Question questions[MAX_QUESTIONS];
int userCount = 0;
int questionCount = 0;

void addUser(char *username, char *password) {
    if (userCount < MAX_USERS) {
        strcpy(users[userCount].username, username);
        strcpy(users[userCount].password, password);
        userCount++;
    } else {
        printf("User limit reached!\n");
    }
}

int authenticateUser(char *username, char *password) {
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0 && 
            strcmp(users[i].password, password) == 0) {
            return 1; // authenticated
        }
    }
    return 0; // authentication failed
}

void addQuestion(char *question, char options[MAX_OPTIONS][OPTION_LEN], int answerIndex) {
    if (questionCount < MAX_QUESTIONS) {
        strcpy(questions[questionCount].question, question);
        for (int i = 0; i < MAX_OPTIONS; i++) {
            strcpy(questions[questionCount].options[i], options[i]);
        }
        questions[questionCount].answerIndex = answerIndex;
        questionCount++;
    } else {
        printf("Question limit reached!\n");
    }
}

void conductExam(char *username) {
    int score = 0;
    printf("Starting exam for user: %s\n", username);
    for (int i = 0; i < questionCount; i++) {
        printf("Q%d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf(" %c) %s\n", 'A' + j, questions[i].options[j]);
        }

        char answer;
        printf("Your answer (A - E): ");
        scanf(" %c", &answer);
        if (answer >= 'A' && answer <= 'A' + MAX_OPTIONS - 1) {
            if (answer - 'A' == questions[i].answerIndex) {
                printf("Correct!\n");
                score++;
            } else {
                printf("Wrong! The correct answer was option %c\n", 'A' + questions[i].answerIndex);
            }
        } else {
            printf("Invalid answer format!\n");
        }
    }
    printf("Exam finished! Your score: %d out of %d\n", score, questionCount);
}

void menu() {
    printf("Welcome to the Online Examination System!\n");
    printf("1. Register\n");
    printf("2. Login\n");
    printf("3. Exit\n");
}

int main() {
    int choice;
    char username[USERNAME_LEN];
    char password[PASSWORD_LEN];

    // Sample Questions and Users (for demonstration purposes)
    char sampleOptions[MAX_OPTIONS][OPTION_LEN] = {
        "Option 1",
        "Option 2",
        "Option 3",
        "Option 4",
        "Option 5"
    };
    addUser("admin", "password");
    addQuestion("What is the capital of France?", sampleOptions, 0); // A
    addQuestion("What is 2 + 2?", sampleOptions, 1); // B
    addQuestion("Which planet is known as the Red Planet?", sampleOptions, 2); // C

    while (1) {
        menu();
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Registering new user.\n");
                printf("Enter username: ");
                scanf("%s", username);
                printf("Enter password: ");
                scanf("%s", password);
                addUser(username, password);
                break;
            case 2:
                printf("Logging in.\n");
                printf("Enter username: ");
                scanf("%s", username);
                printf("Enter password: ");
                scanf("%s", password);
                if (authenticateUser(username, password)) {
                    conductExam(username);
                } else {
                    printf("Authentication failed!\n");
                }
                break;
            case 3:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice, try again!\n");
                break;
        }
    }

    return 0;
}