//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define QUESTION_LENGTH 256
#define OPTION_LENGTH 128
#define MAX_USERS 50
#define NAME_LENGTH 50

typedef struct {
    char question[QUESTION_LENGTH];
    char options[4][OPTION_LENGTH];
    int answer; // index of correct option (0-3)
} Question;

typedef struct {
    char name[NAME_LENGTH];
    int score;
} User;

Question questions[MAX_QUESTIONS];
User users[MAX_USERS];
int questionCount = 0;
int userCount = 0;

void addQuestion(char *q, char *opt1, char *opt2, char *opt3, char *opt4, int ans) {
    strcpy(questions[questionCount].question, q);
    strcpy(questions[questionCount].options[0], opt1);
    strcpy(questions[questionCount].options[1], opt2);
    strcpy(questions[questionCount].options[2], opt3);
    strcpy(questions[questionCount].options[3], opt4);
    questions[questionCount].answer = ans;
    questionCount++;
}

void registerUser() {
    if (userCount >= MAX_USERS) {
        printf("User limit reached.\n");
        return;
    }
    printf("Enter your name: ");
    scanf(" %[^\n]", users[userCount].name);
    users[userCount].score = 0;
    userCount++;
}

void takeExamination() {
    for (int i = 0; i < userCount; i++) {
        printf("\n--- Exam for %s ---\n", users[i].name);
        for (int j = 0; j < questionCount; j++) {
            printf("%d. %s\n", j + 1, questions[j].question);
            for (int k = 0; k < 4; k++) {
                printf("   %c. %s\n", 'A' + k, questions[j].options[k]);
            }
            char choice;
            printf("Your answer (A-D): ");
            scanf(" %c", &choice);
            if (choice - 'A' == questions[j].answer) {
                printf("Correct!\n");
                users[i].score++;
            } else {
                printf("Wrong! The correct answer is %c\n", 'A' + questions[j].answer);
            }
        }
        printf("Total score for %s: %d/%d\n", users[i].name, users[i].score, questionCount);
    }
}

void displayResults() {
    printf("\n--- Final Results ---\n");
    for (int i = 0; i < userCount; i++) {
        printf("%s: %d/%d\n", users[i].name, users[i].score, questionCount);
    }
}

int main() {
    // Adding sample questions
    addQuestion("What is the capital of France?", "Berlin", "Madrid", "Paris", "Rome", 2);
    addQuestion("Which planet is known as the Red Planet?", "Earth", "Mars", "Jupiter", "Saturn", 1);
    addQuestion("Who wrote 'Romeo and Juliet'?", "Charles Dickens", "William Shakespeare", "Mark Twain", "Jane Austen", 1);
    addQuestion("What is 2 + 2?", "3", "4", "2", "5", 1);
    
    while (1) {
        printf("\n--- Online Examination System ---\n");
        printf("1. Register User\n");
        printf("2. Take Examination\n");
        printf("3. Display Results\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        
        int option;
        scanf("%d", &option);
        switch (option) {
            case 1:
                registerUser();
                break;
            case 2:
                takeExamination();
                break;
            case 3:
                displayResults();
                break;
            case 4:
                printf("Exiting the system. Thank you!\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }
    return 0;
}