//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 5
#define MAX_OPTIONS 4
#define BUFFER_SIZE 100

typedef struct {
    char question[BUFFER_SIZE];
    char options[MAX_OPTIONS][BUFFER_SIZE];
    int answer;
} QuizQuestion;

void initializeQuiz(QuizQuestion *quiz) {
    strcpy(quiz[0].question, "What is the capital of France?");
    strcpy(quiz[0].options[0], "1. Berlin");
    strcpy(quiz[0].options[1], "2. Madrid");
    strcpy(quiz[0].options[2], "3. Paris");
    strcpy(quiz[0].options[3], "4. Rome");
    quiz[0].answer = 2;

    strcpy(quiz[1].question, "Which planet is known as the Red Planet?");
    strcpy(quiz[1].options[0], "1. Earth");
    strcpy(quiz[1].options[1], "2. Mars");
    strcpy(quiz[1].options[2], "3. Venus");
    strcpy(quiz[1].options[3], "4. Jupiter");
    quiz[1].answer = 1;

    strcpy(quiz[2].question, "What is the largest animal on Earth?");
    strcpy(quiz[2].options[0], "1. Elephant");
    strcpy(quiz[2].options[1], "2. Blue Whale");
    strcpy(quiz[2].options[2], "3. Great White Shark");
    strcpy(quiz[2].options[3], "4. Giraffe");
    quiz[2].answer = 1;

    strcpy(quiz[3].question, "What is the chemical symbol for gold?");
    strcpy(quiz[3].options[0], "1. Au");
    strcpy(quiz[3].options[1], "2. Ag");
    strcpy(quiz[3].options[2], "3. Pb");
    strcpy(quiz[3].options[3], "4. Fe");
    quiz[3].answer = 0;

    strcpy(quiz[4].question, "Which gas do plants absorb from the atmosphere?");
    strcpy(quiz[4].options[0], "1. Oxygen");
    strcpy(quiz[4].options[1], "2. Nitrogen");
    strcpy(quiz[4].options[2], "3. Carbon Dioxide");
    strcpy(quiz[4].options[3], "4. Hydrogen");
    quiz[4].answer = 2;
}

void displayQuestion(QuizQuestion q) {
    printf("\n%s\n", q.question);
    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("%s\n", q.options[i]);
    }
}

int getUserAnswer() {
    char buffer[BUFFER_SIZE];
    int answer;

    while (1) {
        printf("Please enter the number of your answer (1-%d): ", MAX_OPTIONS);
        fgets(buffer, BUFFER_SIZE, stdin);
        answer = atoi(buffer) - 1; // Convert to zero-indexed

        if (answer >= 0 && answer < MAX_OPTIONS) {
            break;
        } else {
            printf("Invalid input, please try again.\n");
        }
    }

    return answer;
}

void startQuiz() {
    QuizQuestion quiz[MAX_QUESTIONS];
    initializeQuiz(quiz);
    int score = 0;

    printf("Welcome to the Calm Quiz Game!\nLet us begin your journey of knowledge.\n\n");

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        displayQuestion(quiz[i]);
        int userAnswer = getUserAnswer();
        if (userAnswer == quiz[i].answer) {
            printf("Correct! Well done.\n");
            score++;
        } else {
            printf("Oops! The correct answer was %d. %s\n", quiz[i].answer + 1, quiz[i].options[quiz[i].answer]);
        }
    }

    printf("\nQuiz Finished! Your final score is: %d out of %d.\n", score, MAX_QUESTIONS);
    printf("Thank you for playing. Have a calming day!\n");
}

int main() {
    startQuiz();
    return 0;
}