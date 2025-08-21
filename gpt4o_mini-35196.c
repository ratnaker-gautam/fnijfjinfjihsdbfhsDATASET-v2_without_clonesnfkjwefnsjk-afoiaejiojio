//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 5
#define MAX_USERS 10
#define MAX_NAME_LENGTH 50
#define MAX_OPTION_LENGTH 10

typedef struct {
    char question[MAX_NAME_LENGTH];
    char options[4][MAX_OPTION_LENGTH];
    char answer;
} Question;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} User;

void printInstructions() {
    printf("Welcome to the Online Examination System!\n");
    printf("Instructions:\n");
    printf("1. You will be asked a set of questions.\n");
    printf("2. For each question, select the correct option.\n");
    printf("3. Your score will be displayed at the end.\n");
}

void displayQuestion(Question q, int questionNumber) {
    printf("\nQuestion %d: %s\n", questionNumber + 1, q.question);
    for (int i = 0; i < 4; i++) {
        printf("%c) %s\n", 'A' + i, q.options[i]);
    }
}

int getAnswer() {
    char answer;
    printf("Enter your answer (A, B, C, or D): ");
    scanf(" %c", &answer);
    return toupper(answer);
}

int checkAnswer(Question q, char userAnswer) {
    return userAnswer == q.answer;
}

void takeQuiz(Question questions[], User *user) {
    printf("Starting the quiz...\n");
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        displayQuestion(questions[i], i);
        char userAnswer = getAnswer();
        if (checkAnswer(questions[i], userAnswer)) {
            printf("Correct!\n");
            user->score++;
        } else {
            printf("Wrong! The correct answer was %c.\n", questions[i].answer);
        }
    }
    printf("\nQuiz completed!\n");
    printf("Your score is: %d out of %d\n", user->score, MAX_QUESTIONS);
}

void registerUser(User *user) {
    printf("Enter your name: ");
    scanf("%s", user->name);
    user->score = 0;
    printf("User registered successfully. Welcome, %s!\n", user->name);
}

void setupQuestions(Question questions[]) {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "London");
    strcpy(questions[0].options[1], "Paris");
    strcpy(questions[0].options[2], "Berlin");
    strcpy(questions[0].options[3], "Madrid");
    questions[0].answer = 'B';

    strcpy(questions[1].question, "Which planet is known as the Red Planet?");
    strcpy(questions[1].options[0], "Earth");
    strcpy(questions[1].options[1], "Mars");
    strcpy(questions[1].options[2], "Jupiter");
    strcpy(questions[1].options[3], "Saturn");
    questions[1].answer = 'B';

    strcpy(questions[2].question, "What is the largest ocean on Earth?");
    strcpy(questions[2].options[0], "Atlantic Ocean");
    strcpy(questions[2].options[1], "Indian Ocean");
    strcpy(questions[2].options[2], "Arctic Ocean");
    strcpy(questions[2].options[3], "Pacific Ocean");
    questions[2].answer = 'D';

    strcpy(questions[3].question, "Which element has the chemical symbol He?");
    strcpy(questions[3].options[0], "Hydrogen");
    strcpy(questions[3].options[1], "Helium");
    strcpy(questions[3].options[2], "Hafnium");
    strcpy(questions[3].options[3], "Beryllium");
    questions[3].answer = 'B';

    strcpy(questions[4].question, "What is the powerhouse of the cell?");
    strcpy(questions[4].options[0], "Nucleus");
    strcpy(questions[4].options[1], "Mitochondria");
    strcpy(questions[4].options[2], "Ribosome");
    strcpy(questions[4].options[3], "Endoplasmic Reticulum");
    questions[4].answer = 'B';
}

int main() {
    User users[MAX_USERS];
    int userCount = 0;
    Question questions[MAX_QUESTIONS];

    setupQuestions(questions);
    
    while (1) {
        printInstructions();
        registerUser(&users[userCount]);
        userCount++;
        
        takeQuiz(questions, &users[userCount - 1]);
        
        char continueExam;
        printf("Do you want to register another user? (Y/N): ");
        scanf(" %c", &continueExam);
        if (toupper(continueExam) != 'Y') break;
        if (userCount >= MAX_USERS) {
            printf("Maximum number of users reached.\n");
            break;
        }
    }

    printf("Thank you for participating!\n");
    return 0;
}