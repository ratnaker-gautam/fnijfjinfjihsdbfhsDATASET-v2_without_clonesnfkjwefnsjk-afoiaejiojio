//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4
#define BUFFER_SIZE 256

typedef struct {
    char question[BUFFER_SIZE];
    char options[MAX_OPTIONS][BUFFER_SIZE];
    int answer; // correct answer's index (0-based)
} Question;

typedef struct {
    char username[BUFFER_SIZE];
    int score;
} User;

User users[MAX_USERS];
int userCount = 0;
Question questions[MAX_QUESTIONS];
int questionCount = 0;

void loadQuestions() {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "Berlin");
    strcpy(questions[0].options[1], "London");
    strcpy(questions[0].options[2], "Paris");
    strcpy(questions[0].options[3], "Rome");
    questions[0].answer = 2; // Paris

    strcpy(questions[1].question, "What is 2 + 2?");
    strcpy(questions[1].options[0], "3");
    strcpy(questions[1].options[1], "4");
    strcpy(questions[1].options[2], "5");
    strcpy(questions[1].options[3], "6");
    questions[1].answer = 1; // 4

    strcpy(questions[2].question, "Which programming language is known as the language of the web?");
    strcpy(questions[2].options[0], "C");
    strcpy(questions[2].options[1], "PHP");
    strcpy(questions[2].options[2], "Java");
    strcpy(questions[2].options[3], "Assembly");
    questions[2].answer = 1; // PHP

    questionCount = 3; // Total questions loaded
}

void registerUser() {
    printf("Enter your username: ");
    scanf("%s", users[userCount].username);
    users[userCount].score = 0;
    userCount++;
    printf("User registered successfully!\n");
}

void takeExam(User *user) {
    printf("Starting exam for user: %s\n", user->username);
    for (int i = 0; i < questionCount; i++) {
        printf("Q%d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("   %d) %s\n", j + 1, questions[i].options[j]);
        }
        printf("Your answer (1-%d): ", MAX_OPTIONS);
        int answer;
        scanf("%d", &answer);
        if (answer - 1 == questions[i].answer) {
            printf("Correct!\n");
            user->score++;
        } else {
            printf("Wrong! The correct answer is: %s\n", questions[i].options[questions[i].answer]);
        }
    }
    printf("Exam completed! Your score: %d out of %d\n", user->score, questionCount);
}

void displayScores() {
    printf("\nUser Scores:\n");
    for (int i = 0; i < userCount; i++) {
        printf("%s: %d\n", users[i].username, users[i].score);
    }
}

int main() {
    loadQuestions();
    while (1) {
        printf("\nOnline Examination System\n");
        printf("1. Register\n");
        printf("2. Take Exam\n");
        printf("3. Display Scores\n");
        printf("4. Exit\n");
        printf("Choose an option: ");

        int option;
        scanf("%d", &option);

        switch (option) {
            case 1:
                registerUser();
                break;
            case 2: {
                if (userCount == 0) {
                    printf("No users registered! Please register first.\n");
                } else {
                    printf("Select user:\n");
                    for (int i = 0; i < userCount; i++) {
                        printf("%d. %s\n", i + 1, users[i].username);
                    }
                    printf("Choose a user (1-%d): ", userCount);
                    int userIndex;
                    scanf("%d", &userIndex);
                    takeExam(&users[userIndex - 1]);
                }
                break;
            }
            case 3:
                displayScores();
                break;
            case 4:
                printf("Exiting the system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }
    return 0;
}