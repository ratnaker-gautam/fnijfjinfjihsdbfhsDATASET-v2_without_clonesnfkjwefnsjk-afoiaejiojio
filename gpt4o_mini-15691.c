//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_USERS 100
#define MAX_QUESTIONS 50
#define MAX_OPTIONS 4
#define MAX_ATTEMPTS 3

typedef struct {
    char question[256];
    char options[MAX_OPTIONS][100];
    int answer; // 0-based index for correct option
} Question;

typedef struct {
    char username[50];
    int score;
} User;

User users[MAX_USERS];
int userCount = 0;
Question questions[MAX_QUESTIONS];
int questionCount = 0;

void initializeQuestions() {
    // Populate some questions for the exam
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "Berlin");
    strcpy(questions[0].options[1], "Madrid");
    strcpy(questions[0].options[2], "Paris");
    strcpy(questions[0].options[3], "Rome");
    questions[0].answer = 2;

    strcpy(questions[1].question, "What is 2 + 2?");
    strcpy(questions[1].options[0], "3");
    strcpy(questions[1].options[1], "4");
    strcpy(questions[1].options[2], "5");
    strcpy(questions[1].options[3], "6");
    questions[1].answer = 1;

    questionCount = 2; // Number of questions initialized
}

int authenticateUser(const char* username) {
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0) {
            return i; // Return index if user exists
        }
    }
    if (userCount < MAX_USERS) {
        strcpy(users[userCount].username, username);
        users[userCount].score = 0;
        return userCount++; // Creation and return new user index
    }
    return -1; // Error: user limit reached
}

void printQuestion(int qIndex) {
    printf("%s\n", questions[qIndex].question);
    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("%d. %s\n", i + 1, questions[qIndex].options[i]);
    }
}

void takeExam(int userIndex) {
    int userScore = 0;
    for (int i = 0; i < questionCount; i++) {
        int attempt = 0;
        int answer = -1;
        while (attempt < MAX_ATTEMPTS) {
            printQuestion(i);
            printf("Your answer (1-%d): ", MAX_OPTIONS);
            scanf("%d", &answer);
            if (answer < 1 || answer > MAX_OPTIONS) {
                printf("Invalid answer, please try again.\n");
                attempt++;
                if (attempt >= MAX_ATTEMPTS) {
                    printf("Too many invalid attempts. Moving to next question.\n");
                    break;
                }
            } else {
                if (answer - 1 == questions[i].answer) {
                    userScore++;
                    printf("Correct! You've gained a point.\n");
                } else {
                    printf("That's incorrect. The correct answer was %d. %s\n", questions[i].answer + 1, questions[i].options[questions[i].answer]);
                }
                break;
            }
        }
    }
    users[userIndex].score = userScore;
    printf("Your final score is: %d out of %d\n", userScore, questionCount);
}

int main() {
    char username[50];
    initializeQuestions();

    printf("Welcome to the Online Examination System\n");
    printf("Please enter your username: ");
    scanf("%s", username);

    int userIndex = authenticateUser(username);
    if (userIndex == -1) {
        printf("Could not authenticate or register the user. Please try again later.\n");
        return 1;
    }

    printf("User %s authenticated. Starting the exam...\n", username);
    takeExam(userIndex);

    printf("Thank you for participating! Your current score has been noted.\n");
    return 0;
}