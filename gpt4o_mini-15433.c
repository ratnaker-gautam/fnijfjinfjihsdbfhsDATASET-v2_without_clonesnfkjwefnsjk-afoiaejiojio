//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 50
#define MAX_OPTIONS 4
#define MAX_NAME_LEN 50

typedef struct {
    char question[256];
    char options[MAX_OPTIONS][100];
    int answer;  // Option index that is correct (0-indexed)
} Question;

typedef struct {
    char name[MAX_NAME_LEN];
    int totalQuestions;
    int score;
} User;

void displayWelcome() {
    printf("==================================\n");
    printf("    Welcome to Online Exam System  \n");
    printf("==================================\n");
}

void displayInstructions() {
    printf("Instructions:\n");
    printf("1. You will be asked a series of questions.\n");
    printf("2. Select the correct option by entering the option number.\n");
    printf("3. You will receive 1 point for each correct answer.\n");
    printf("4. Type '-1' to quit the exam at any time.\n");
}

void initializeQuestions(Question *questions, int *totalQuestions) {
    *totalQuestions = 5; // Setting the number of questions
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "Berlin");
    strcpy(questions[0].options[1], "Madrid");
    strcpy(questions[0].options[2], "Paris");
    strcpy(questions[0].options[3], "Lisbon");
    questions[0].answer = 2;

    strcpy(questions[1].question, "Which planet is known as the Red Planet?");
    strcpy(questions[1].options[0], "Earth");
    strcpy(questions[1].options[1], "Mars");
    strcpy(questions[1].options[2], "Venus");
    strcpy(questions[1].options[3], "Jupiter");
    questions[1].answer = 1;

    strcpy(questions[2].question, "What is the largest mammal in the world?");
    strcpy(questions[2].options[0], "Elephant");
    strcpy(questions[2].options[1], "Blue Whale");
    strcpy(questions[2].options[2], "Giraffe");
    strcpy(questions[2].options[3], "Shark");
    questions[2].answer = 1;

    strcpy(questions[3].question, "Who wrote 'Hamlet'?");
    strcpy(questions[3].options[0], "Charles Dickens");
    strcpy(questions[3].options[1], "Mark Twain");
    strcpy(questions[3].options[2], "William Shakespeare");
    strcpy(questions[3].options[3], "Leo Tolstoy");
    questions[3].answer = 2;

    strcpy(questions[4].question, "What element does 'O' represent on the periodic table?");
    strcpy(questions[4].options[0], "Osmium");
    strcpy(questions[4].options[1], "Oxygen");
    strcpy(questions[4].options[2], "Gold");
    strcpy(questions[4].options[3], "Iron");
    questions[4].answer = 1;
}

void conductExam(Question *questions, int totalQuestions, User *user) {
    printf("Hello, %s! Welcome to the exam.\n", user->name);
    for (int i = 0; i < totalQuestions; i++) {
        printf("\nQuestion %d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%d. %s\n", j + 1, questions[i].options[j]);
        }
        printf("Enter your answer (1-%d or -1 to quit): ", MAX_OPTIONS);
        
        int answer;
        scanf("%d", &answer);
        
        if (answer == -1) {
            printf("You chose to quit the exam. Your score: %d\n", user->score);
            return;
        }
        
        if (answer - 1 == questions[i].answer) {
            user->score++;
            printf("Correct!\n");
        } else {
            printf("Wrong! The correct answer was: %s\n", questions[i].options[questions[i].answer]);
        }
    }
    printf("Exam finished! Your total score is: %d out of %d.\n", user->score, totalQuestions);
}

int main() {
    User user;
    Question questions[MAX_QUESTIONS];
    int totalQuestions;

    displayWelcome();
    printf("Please enter your name: ");
    fgets(user.name, sizeof(user.name), stdin);
    user.name[strcspn(user.name, "\n")] = 0; // Remove newline character
    user.score = 0;
    
    displayInstructions();
    initializeQuestions(questions, &totalQuestions);
    conductExam(questions, totalQuestions, &user);

    printf("Thank you for participating in the exam, %s!\n", user.name);
    return 0;
}