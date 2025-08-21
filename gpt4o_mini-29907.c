//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_STRING_LEN 100

typedef struct {
    char question[MAX_STRING_LEN];
    char options[4][MAX_STRING_LEN];
    char correctOption;
} Question;

void printWelcomeMessage() {
    printf("Welcome to the Online Examination System!\n");
    printf("We appreciate your participation.\n");
    printf("Let's get started with the exam, shall we?\n\n");
}

void displayQuestion(Question q, int questionNumber) {
    printf("Question %d: %s\n", questionNumber + 1, q.question);
    for (int i = 0; i < 4; i++) {
        printf("Option %c: %s\n", 'A' + i, q.options[i]);
    }
}

char getAnswer() {
    char answer;
    while (1) {
        printf("Your answer (A/B/C/D): ");
        scanf(" %c", &answer);
        if (answer >= 'A' && answer <= 'D') {
            return answer;
        } else {
            printf("That's not a valid option. Please try again.\n");
        }
    }
}

void calculateScore(Question questions[], char answers[], int *score) {
    *score = 0;
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        if (answers[i] == questions[i].correctOption) {
            (*score)++;
        }
    }
}

void takeExam(Question questions[]) {
    char answers[MAX_QUESTIONS];
    printf("You will be presented with %d questions.\n", MAX_QUESTIONS);
    printf("Please answer honestly, and remember: every effort counts!\n\n");

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        displayQuestion(questions[i], i);
        answers[i] = getAnswer();
    }

    int score;
    calculateScore(questions, answers, &score);
    printf("\nThank you for completing the exam!\n");
    printf("Your score is: %d out of %d\n\n", score, MAX_QUESTIONS);
}

void thankYouMessage() {
    printf("We express our heartfelt gratitude for your participation!\n");
    printf("Your efforts contribute greatly to the success of this examination system.\n");
    printf("We wish you all the best in your future endeavors!\n");
}

int main() {
    Question questions[MAX_QUESTIONS] = {
        {"What is the capital of France?", {"A) Berlin", "B) Madrid", "C) Paris", "D) Rome"}, 'C'},
        {"What is 2 + 2?", {"A) 3", "B) 4", "C) 5", "D) 6"}, 'B'},
        {"What is the color of the sky?", {"A) Blue", "B) Green", "C) Yellow", "D) Red"}, 'A'},
        {"Which planet is known as the Red Planet?", {"A) Earth", "B) Mars", "C) Jupiter", "D) Saturn"}, 'B'},
        {"What is the largest mammal?", {"A) Elephant", "B) Blue Whale", "C) Giraffe", "D) Rhino"}, 'B'}
    };

    printWelcomeMessage();

    int choice;
    do {
        takeExam(questions);
        printf("Do you want to reattempt the exam? (1 for Yes, 0 for No): ");
        scanf("%d", &choice);
    } while (choice == 1);

    thankYouMessage();
    return 0;
}