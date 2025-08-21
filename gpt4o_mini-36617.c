//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_QUESTIONS 10
#define QUESTION_LENGTH 256

typedef struct {
    char question[QUESTION_LENGTH];
    char options[4][50];
    int correctOption;
} Question;

typedef struct {
    char username[50];
    int score;
} User;

Question examQuestions[MAX_QUESTIONS];
User users[MAX_USERS];
int userCount = 0;

void initializeQuestions() {
    // Sample questions
    strcpy(examQuestions[0].question, "What is the capital of France?");
    strcpy(examQuestions[0].options[0], "1. Berlin");
    strcpy(examQuestions[0].options[1], "2. Madrid");
    strcpy(examQuestions[0].options[2], "3. Paris");
    strcpy(examQuestions[0].options[3], "4. Rome");
    examQuestions[0].correctOption = 2;

    strcpy(examQuestions[1].question, "Which programming language is known as 'the mother of all languages'?");
    strcpy(examQuestions[1].options[0], "1. C");
    strcpy(examQuestions[1].options[1], "2. Assembly");
    strcpy(examQuestions[1].options[2], "3. Python");
    strcpy(examQuestions[1].options[3], "4. Java");
    examQuestions[1].correctOption = 1;

    // Add more questions as needed
}

void registerUser() {
    if (userCount < MAX_USERS) {
        printf("Enter username: ");
        scanf("%s", users[userCount].username);
        users[userCount].score = 0;
        userCount++;
    } else {
        printf("User limit reached.\n");
    }
}

void conductExam() {
    for (int i = 0; i < userCount; i++) {
        printf("\nUser: %s\n", users[i].username);
        for (int j = 0; j < 2; j++) { // Iterate through the questions
            printf("%s\n", examQuestions[j].question);
            for (int k = 0; k < 4; k++) {
                printf("%s\n", examQuestions[j].options[k]);
            }
            printf("Select an option (1-4): ");
            int answer;
            scanf("%d", &answer);
            if (answer - 1 == examQuestions[j].correctOption) {
                printf("Correct!\n");
                users[i].score++;
            } else {
                printf("Incorrect. The correct answer was %d.\n", examQuestions[j].correctOption + 1);
            }
        }
    }
}

void displayScores() {
    printf("\nScores:\n");
    for (int i = 0; i < userCount; i++) {
        printf("User: %s, Score: %d\n", users[i].username, users[i].score);
    }
}

int main() {
    int choice;
    
    initializeQuestions();
    
    do {
        printf("\nOnline Examination System\n");
        printf("1. Register User\n");
        printf("2. Conduct Exam\n");
        printf("3. Display Scores\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                conductExam();
                break;
            case 3:
                displayScores();
                break;
            case 4:
                printf("Exiting the system.\n");
                break;
            default:
                printf("Invalid option! Try again.\n");
        }
    } while (choice != 4);
    
    return 0;
}