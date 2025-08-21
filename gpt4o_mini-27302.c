//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_QUESTIONS 50
#define MAX_OPTIONS 4

typedef struct {
    char question[256];
    char options[MAX_OPTIONS][256];
    int answer; // 0-indexed
} Question;

typedef struct {
    char username[50];
    char password[50];
    int score;
} User;

User users[MAX_USERS];
int userCount = 0;

Question questions[MAX_QUESTIONS];
int questionCount = 0;

void addUser(const char *username, const char *password) {
    if (userCount < MAX_USERS) {
        strcpy(users[userCount].username, username);
        strcpy(users[userCount].password, password);
        users[userCount].score = 0;
        userCount++;
    } else {
        printf("User limit reached!\n");
    }
}

int authenticateUser(const char *username, const char *password) {
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0 &&
            strcmp(users[i].password, password) == 0) {
            return i; // Return user index
        }
    }
    return -1; // Invalid user
}

void addQuestion(const char *questionText, const char options[MAX_OPTIONS][256], int correctOption) {
    if (questionCount < MAX_QUESTIONS) {
        strcpy(questions[questionCount].question, questionText);
        for (int i = 0; i < MAX_OPTIONS; i++) {
            strcpy(questions[questionCount].options[i], options[i]);
        }
        questions[questionCount].answer = correctOption;
        questionCount++;
    } else {
        printf("Question limit reached!\n");
    }
}

void conductExamination(int userIndex) {
    int score = 0;
    for (int i = 0; i < questionCount; i++) {
        printf("Question %d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%d. %s\n", j + 1, questions[i].options[j]);
        }
        
        int userAnswer;
        printf("Your answer (1-%d): ", MAX_OPTIONS);
        scanf("%d", &userAnswer);
        if (userAnswer - 1 == questions[i].answer) {
            score++;
        }
    }
    users[userIndex].score = score;
    printf("You scored %d out of %d.\n", score, questionCount);
}

void displayUsers() {
    printf("Registered Users:\n");
    for (int i = 0; i < userCount; i++) {
        printf("User %d: %s, Score: %d\n", i + 1, users[i].username, users[i].score);
    }
}

int main() {
    int choice;
    char username[50], password[50];
    char questionText[256];
    char options[MAX_OPTIONS][256];
    int correctOption;

    // Sample questions for demonstration
    strcpy(options[0], "Option A");
    strcpy(options[1], "Option B");
    strcpy(options[2], "Option C");
    strcpy(options[3], "Option D");
    addQuestion("What is the capital of France?", options, 0);
    strcpy(options[0], "2");
    strcpy(options[1], "4");
    strcpy(options[2], "6");
    strcpy(options[3], "8");
    addQuestion("What is 2 + 2?", options, 1);

    do {
        printf("\n*** Online Examination System ***\n");
        printf("1. Register User\n");
        printf("2. Login User\n");
        printf("3. Display Users\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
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
                int userIndex = authenticateUser(username, password);
                if (userIndex != -1) {
                    printf("Login successful! Welcome, %s.\n", users[userIndex].username);
                    conductExamination(userIndex);
                } else {
                    printf("Invalid credentials!\n");
                }
                break;

            case 3:
                displayUsers();
                break;

            case 4:
                printf("Exiting the system.\n");
                break;

            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}