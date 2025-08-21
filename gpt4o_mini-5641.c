//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4
#define MAX_LEN 100

typedef struct {
    char question[MAX_LEN];
    char options[MAX_OPTIONS][MAX_LEN];
    int answer; // index of the correct option
} QuizQuestion;

typedef struct {
    char username[MAX_LEN];
    char password[MAX_LEN];
    int score;
} User;

User users[MAX_USERS];
int userCount = 0;
QuizQuestion quiz[MAX_QUESTIONS];
int questionCount = 0;

void loadQuiz() {
    // Sample questions. In a real application, these would likely come from a database or file.
    strcpy(quiz[0].question, "What is the capital of France?");
    strcpy(quiz[0].options[0], "Berlin");
    strcpy(quiz[0].options[1], "Madrid");
    strcpy(quiz[0].options[2], "Paris");
    strcpy(quiz[0].options[3], "Rome");
    quiz[0].answer = 2; // 'Paris'

    strcpy(quiz[1].question, "What is 2 + 2?");
    strcpy(quiz[1].options[0], "3");
    strcpy(quiz[1].options[1], "4");
    strcpy(quiz[1].options[2], "5");
    strcpy(quiz[1].options[3], "6");
    quiz[1].answer = 1; // '4'

    questionCount = 2; // Update the question count
}

void registerUser() {
    if (userCount >= MAX_USERS) {
        printf("User limit reached.\n");
        return;
    }
    
    printf("Enter username: ");
    scanf("%s", users[userCount].username);
    printf("Enter password: ");
    scanf("%s", users[userCount].password);
    users[userCount].score = 0; // Initialize score to 0
    userCount++;
    printf("User registered successfully!\n");
}

int loginUser(char *username, char *password) {
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0 &&
            strcmp(users[i].password, password) == 0) {
            return i; // Return user index if login is successful
        }
    }
    return -1; // Return -1 if login fails
}

void takeQuiz(int userIndex) {
    printf("Starting the quiz...\n");
    for (int i = 0; i < questionCount; i++) {
        printf("Question %d: %s\n", i + 1, quiz[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%d: %s\n", j + 1, quiz[i].options[j]);
        }

        int answer;
        printf("Your answer (1-%d): ", MAX_OPTIONS);
        scanf("%d", &answer);

        if (answer - 1 == quiz[i].answer) {
            printf("Correct!\n");
            users[userIndex].score++;
        } else {
            printf("Incorrect. The correct answer was: %s\n", quiz[i].options[quiz[i].answer]);
        }
    }
    printf("Quiz finished! Your score: %d/%d\n", users[userIndex].score, questionCount);
}

int main() {
    loadQuiz();
    int choice;

    do {
        printf("\nOnline Examination System\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        if (choice == 1) {
            registerUser();
        } else if (choice == 2) {
            char username[MAX_LEN], password[MAX_LEN];
            printf("Enter username: ");
            scanf("%s", username);
            printf("Enter password: ");
            scanf("%s", password);

            int userIndex = loginUser(username, password);
            if (userIndex != -1) {
                printf("Login successful!\n");
                takeQuiz(userIndex);
            } else {
                printf("Invalid credentials. Please try again.\n");
            }
        }
    } while (choice != 3);
    
    printf("Exiting the system. Goodbye!\n");
    return 0;
}