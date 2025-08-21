//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define TOKEN_VALUE 10

// Structure to hold a question and its answer
typedef struct {
    char question[100];
    char answer[50];
} Question;

void initializeQuestions(Question questions[MAX_QUESTIONS]) {
    strcpy(questions[0].question, "What are you grateful for in life?");
    strcpy(questions[0].answer, "family");

    strcpy(questions[1].question, "Name one thing that brings you peace.");
    strcpy(questions[1].answer, "nature");

    strcpy(questions[2].question, "What is a recent achievement you are proud of?");
    strcpy(questions[2].answer, "job");

    strcpy(questions[3].question, "Who in your life are you thankful for?");
    strcpy(questions[3].answer, "friends");

    strcpy(questions[4].question, "What is something you enjoy doing that makes you happy?");
    strcpy(questions[4].answer, "hobbies");
}

int askQuestion(Question q) {
    char userAnswer[50];
    printf("%s\n", q.question);
    printf("Your answer: ");
    fgets(userAnswer, sizeof(userAnswer), stdin);
    userAnswer[strcspn(userAnswer, "\n")] = 0; // Remove newline character

    if (strstr(userAnswer, q.answer) != NULL) {
        printf("Correct! You've collected a gratitude token!\n\n");
        return 1; // Token collected
    } else {
        printf("That's okay! Remember, all gratitude counts!\n\n");
        return 0; // No token collected
    }
}

int main() {
    Question questions[MAX_QUESTIONS];
    initializeQuestions(questions);

    int totalTokens = 0;
    char continueGame;

    printf("Welcome to Thankful Quest!\n");
    printf("In this game, you will answer gratitude-related questions and collect tokens.\n");
    printf("For each correct answer, you will receive a gratitude token worth %d points.\n\n", TOKEN_VALUE);

    do {
        for (int i = 0; i < MAX_QUESTIONS; i++) {
            printf("Question %d:\n", i + 1);
            totalTokens += askQuestion(questions[i]);
        }

        printf("You completed the quest! You collected %d gratitude tokens!\n", totalTokens);
        printf("Your total score: %d\n", totalTokens * TOKEN_VALUE);
        
        printf("Do you want to play again? (y/n): ");
        scanf(" %c", &continueGame);
        getchar(); // To consume the newline character after scanf
        totalTokens = 0; // Reset tokens for next game
    } while (continueGame == 'y' || continueGame == 'Y');

    printf("Thank you for playing Thankful Quest! Remember to keep gratitude in your heart!\n");
    return 0;
}