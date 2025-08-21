//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_OPTIONS 4
#define MAX_LEN 100

typedef struct {
    char question[MAX_LEN];
    char options[MAX_OPTIONS][MAX_LEN];
    int answer; // Index of the correct answer
} Question;

Question quiz[MAX_QUESTIONS];

// Function to initialize the quiz questions
void initQuiz() {
    strcpy(quiz[0].question, "What is the capital of France?");
    strcpy(quiz[0].options[0], "1. Berlin");
    strcpy(quiz[0].options[1], "2. Madrid");
    strcpy(quiz[0].options[2], "3. Paris");
    strcpy(quiz[0].options[3], "4. Rome");
    quiz[0].answer = 2;

    strcpy(quiz[1].question, "Which planet is known as the Red Planet?");
    strcpy(quiz[1].options[0], "1. Earth");
    strcpy(quiz[1].options[1], "2. Venus");
    strcpy(quiz[1].options[2], "3. Mars");
    strcpy(quiz[1].options[3], "4. Jupiter");
    quiz[1].answer = 2;

    strcpy(quiz[2].question, "Who wrote 'Hamlet'?");
    strcpy(quiz[2].options[0], "1. Charles Dickens");
    strcpy(quiz[2].options[1], "2. Mark Twain");
    strcpy(quiz[2].options[2], "3. William Shakespeare");
    strcpy(quiz[2].options[3], "4. J.K. Rowling");
    quiz[2].answer = 2;

    strcpy(quiz[3].question, "What is the largest mammal in the world?");
    strcpy(quiz[3].options[0], "1. Elephant");
    strcpy(quiz[3].options[1], "2. Blue Whale");
    strcpy(quiz[3].options[2], "3. Giraffe");
    strcpy(quiz[3].options[3], "4. Great White Shark");
    quiz[3].answer = 1;

    strcpy(quiz[4].question, "What is the boiling point of water in Celsius?");
    strcpy(quiz[4].options[0], "1. 100");
    strcpy(quiz[4].options[1], "2. 90");
    strcpy(quiz[4].options[2], "3. 80");
    strcpy(quiz[4].options[3], "4. 110");
    quiz[4].answer = 0;
}

// Function to conduct the quiz
void startQuiz() {
    int score = 0;
    int userAnswer;

    printf("\n*** Welcome to the Online Examination System! ***\n");
    printf("Let's see how much you know! Answer the following questions:\n\n");

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("%s\n", quiz[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%s\n", quiz[i].options[j]);
        }
        printf("Your answer (enter the option number): ");
        scanf("%d", &userAnswer);

        if (userAnswer - 1 == quiz[i].answer) {
            printf("Correct! 🎉\n\n");
            score++;
        } else {
            printf("Oops! The correct answer was: %d. %s\n\n", quiz[i].answer + 1, quiz[i].options[quiz[i].answer]);
        }
    }

    printf("You've completed the quiz! Your score: %d out of %d\n", score, MAX_QUESTIONS);
    printf("Thank you for participating! 🌟\n");
}

// Main function
int main() {
    initQuiz();
    startQuiz();
    return 0;
}