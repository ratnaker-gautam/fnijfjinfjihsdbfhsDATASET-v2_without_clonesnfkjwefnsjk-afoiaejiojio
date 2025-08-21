//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5

typedef struct {
    char question[256];
    char options[4][100];
    char answer;
} QuizQuestion;

void printInstructions() {
    printf("\n\033[1;36mWelcome to the Fun Quiz Game!\033[0m\n");
    printf("Answer the questions by typing the letter corresponding to your choice.\n");
    printf("Let's see how much you know! Good luck!\n\n");
}

void initializeQuestions(QuizQuestion questions[]) {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "A. Berlin");
    strcpy(questions[0].options[1], "B. Madrid");
    strcpy(questions[0].options[2], "C. Paris");
    strcpy(questions[0].options[3], "D. Rome");
    questions[0].answer = 'C';

    strcpy(questions[1].question, "Which planet is known as the Red Planet?");
    strcpy(questions[1].options[0], "A. Earth");
    strcpy(questions[1].options[1], "B. Mars");
    strcpy(questions[1].options[2], "C. Jupiter");
    strcpy(questions[1].options[3], "D. Venus");
    questions[1].answer = 'B';

    strcpy(questions[2].question, "What is the chemical symbol for Water?");
    strcpy(questions[2].options[0], "A. H2O");
    strcpy(questions[2].options[1], "B. O2");
    strcpy(questions[2].options[2], "C. CO2");
    strcpy(questions[2].options[3], "D. He");
    questions[2].answer = 'A';

    strcpy(questions[3].question, "Which gas do plants absorb from the atmosphere?");
    strcpy(questions[3].options[0], "A. Oxygen");
    strcpy(questions[3].options[1], "B. Nitrogen");
    strcpy(questions[3].options[2], "C. Carbon Dioxide");
    strcpy(questions[3].options[3], "D. Hydrogen");
    questions[3].answer = 'C';

    strcpy(questions[4].question, "What is the largest mammal in the world?");
    strcpy(questions[4].options[0], "A. Elephant");
    strcpy(questions[4].options[1], "B. Blue Whale");
    strcpy(questions[4].options[2], "C. Great White Shark");
    strcpy(questions[4].options[3], "D. Giraffe");
    questions[4].answer = 'B';
}

void conductQuiz(QuizQuestion questions[]) {
    char userAnswer;
    int score = 0;

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("\033[1;34mQuestion %d: \033[0m%s\n", i + 1, questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("%s\n", questions[i].options[j]);
        }
        printf("Your answer (A/B/C/D): ");
        scanf(" %c", &userAnswer);
        userAnswer = toupper(userAnswer);

        if (userAnswer == questions[i].answer) {
            printf("\033[1;32mCorrect answer! Great job!\033[0m\n\n");
            score++;
        } else {
            printf("\033[1;31mOops! The correct answer was %c.\033[0m\n\n", questions[i].answer);
        }
    }

    printf("\033[1;35mQuiz completed! Your final score is %d out of %d.\033[0m\n", score, MAX_QUESTIONS);
}

int main() {
    printf("\033[1;33mLet's have some fun!\033[0m\n");
    
    QuizQuestion questions[MAX_QUESTIONS];
    initializeQuestions(questions);
    
    printInstructions();
    conductQuiz(questions);
    
    printf("\033[1;36mThank you for playing! Have a fabulous day!\033[0m\n");
    return 0;
}