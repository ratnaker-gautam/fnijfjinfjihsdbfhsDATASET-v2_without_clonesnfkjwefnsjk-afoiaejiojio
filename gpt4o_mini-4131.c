//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_QUESTIONS 10

typedef struct {
    char question[256];
    char options[4][100];
    int answer; // 0-based index of the correct answer
} Question;

typedef struct {
    char username[50];
    int score;
} User;

User users[MAX_USERS];
int userCount = 0;

Question questions[MAX_QUESTIONS];
int questionCount = 0;

void loadQuestions() {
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

    // More questions can be added similarly.
    questionCount = 2; // Update this if more questions are added
}

void registerUser() {
    if (userCount >= MAX_USERS) {
        printf("User limit reached!\n");
        return;
    }
    printf("Enter username: ");
    scanf("%s", users[userCount].username);
    users[userCount].score = 0;
    userCount++;
    printf("User registered successfully!\n");
}

void conductExam(const char *username) {
    int i, answer;
    for (i = 0; i < questionCount; i++) {
        printf("%s\n", questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("%d. %s\n", j + 1, questions[i].options[j]);
        }
        printf("Your answer (1-4): ");
        scanf("%d", &answer);
        if (answer - 1 == questions[i].answer) {
            printf("Correct!\n");
            for (int k = 0; k < userCount; k++) {
                if (strcmp(users[k].username, username) == 0) {
                    users[k].score++;
                }
            }
        } else {
            printf("Wrong. The correct answer was %d. %s\n", questions[i].answer + 1, questions[i].options[questions[i].answer]);
        }
    }
}

void viewResults(const char *username) {
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0) {
            printf("User: %s, Score: %d/%d\n", username, users[i].score, questionCount);
            return;
        }
    }
    printf("User not found!\n");
}

int main() {
    int choice;
    char username[50];
    loadQuestions();

    while (1) {
        printf("\nOnline Examination System\n");
        printf("1. Register User\n");
        printf("2. Conduct Exam\n");
        printf("3. View Results\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                printf("Enter username to take the exam: ");
                scanf("%s", username);
                conductExam(username);
                break;
            case 3:
                printf("Enter username to view results: ");
                scanf("%s", username);
                viewResults(username);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }
    return 0;
}