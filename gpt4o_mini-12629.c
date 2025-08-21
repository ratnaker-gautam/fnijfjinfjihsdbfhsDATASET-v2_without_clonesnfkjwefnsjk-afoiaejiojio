//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_USERS 100

typedef struct {
    char question[256];
    char options[4][100];
    int answer; // Store the index of the correct answer
} Question;

typedef struct {
    char username[50];
    int score;
} User;

// Function prototypes
void loadQuestions(Question *questions);
void takeExam(User *user, Question *questions);
void saveResults(User *user);
void displayInstructions();

int main() {
    User users[MAX_USERS];
    Question questions[MAX_QUESTIONS];
    int numUsers = 0;
    int choice;

    loadQuestions(questions);
    displayInstructions();

    do {
        printf("\nMenu:\n1. Take Exam\n2. View Results\n3. Exit\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (numUsers >= MAX_USERS) {
                    printf("User limit reached!\n");
                    break;
                }
                printf("Enter your username: ");
                scanf("%s", users[numUsers].username);
                takeExam(&users[numUsers], questions);
                saveResults(&users[numUsers]);
                numUsers++;
                break;

            case 2:
                printf("\nResults:\n");
                for (int i = 0; i < numUsers; i++) {
                    printf("User: %s, Score: %d\n", users[i].username, users[i].score);
                }
                break;

            case 3:
                printf("Exiting the program.\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 3);

    return 0;
}

void loadQuestions(Question *questions) {
    // Sample questions
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "Berlin");
    strcpy(questions[0].options[1], "Madrid");
    strcpy(questions[0].options[2], "Paris");
    strcpy(questions[0].options[3], "Lisbon");
    questions[0].answer = 2;

    strcpy(questions[1].question, "Which planet is known as the Red Planet?");
    strcpy(questions[1].options[0], "Earth");
    strcpy(questions[1].options[1], "Mars");
    strcpy(questions[1].options[2], "Jupiter");
    strcpy(questions[1].options[3], "Saturn");
    questions[1].answer = 1;

    strcpy(questions[2].question, "What is the largest ocean on Earth?");
    strcpy(questions[2].options[0], "Atlantic Ocean");
    strcpy(questions[2].options[1], "Indian Ocean");
    strcpy(questions[2].options[2], "Arctic Ocean");
    strcpy(questions[2].options[3], "Pacific Ocean");
    questions[2].answer = 3;

    strcpy(questions[3].question, "Which gas do plants absorb?");
    strcpy(questions[3].options[0], "Oxygen");
    strcpy(questions[3].options[1], "Carbon Dioxide");
    strcpy(questions[3].options[2], "Nitrogen");
    strcpy(questions[3].options[3], "Hydrogen");
    questions[3].answer = 1;

    strcpy(questions[4].question, "Which element has the chemical symbol O?");
    strcpy(questions[4].options[0], "Gold");
    strcpy(questions[4].options[1], "Oxygen");
    strcpy(questions[4].options[2], "Silver");
    strcpy(questions[4].options[3], "Iron");
    questions[4].answer = 1;
}

void takeExam(User *user, Question *questions) {
    user->score = 0;
    int answer;

    printf("\nStarting the Exam...\n");
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("\nQuestion %d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("%d. %s\n", j + 1, questions[i].options[j]);
        }
        printf("Your answer (1-4): ");
        scanf("%d", &answer);
        if (answer - 1 == questions[i].answer) {
            user->score++;
            printf("Correct!\n");
        } else {
            printf("Wrong! The correct answer was %s.\n", questions[i].options[questions[i].answer]);
        }
    }
    printf("Exam Finished! Your score: %d/%d\n", user->score, MAX_QUESTIONS);
}

void saveResults(User *user) {
    FILE *file = fopen("results.txt", "a");
    if (file != NULL) {
        fprintf(file, "User: %s, Score: %d\n", user->username, user->score);
        fclose(file);
    } else {
        printf("Error saving results!\n");
    }
}

void displayInstructions() {
    printf("Welcome to the Online Examination System!\n");
    printf("Instructions:\n");
    printf("1. You can take the exam by selecting option 1.\n");
    printf("2. After completing the exam, your score will be displayed.\n");
    printf("3. Option 2 allows you to view results of all users.\n");
    printf("4. To exit, select option 3.\n");
}