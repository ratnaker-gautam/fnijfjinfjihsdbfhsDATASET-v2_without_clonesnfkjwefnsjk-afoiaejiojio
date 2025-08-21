//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define QUESTION_LENGTH 128
#define ANSWER_LENGTH 32

typedef struct {
    char question[QUESTION_LENGTH];
    char answer[ANSWER_LENGTH];
} QuizQuestion;

void initializeQuiz(QuizQuestion *quiz);
void shuffleQuiz(QuizQuestion *quiz);
void playQuiz(QuizQuestion *quiz);
void displayScore(int score);

int main() {
    QuizQuestion quiz[MAX_QUESTIONS];
    initializeQuiz(quiz);
    shuffleQuiz(quiz);
    playQuiz(quiz);
    return 0;
}

void initializeQuiz(QuizQuestion *quiz) {
    strcpy(quiz[0].question, "What is the atomic number of Hydrogen?");
    strcpy(quiz[0].answer, "1");

    strcpy(quiz[1].question, "What element has the symbol 'He'?");
    strcpy(quiz[1].answer, "Helium");

    strcpy(quiz[2].question, "Which element is represented by 'Li'?");
    strcpy(quiz[2].answer, "Lithium");

    strcpy(quiz[3].question, "What is the most abundant element in the universe?");
    strcpy(quiz[3].answer, "Hydrogen");

    strcpy(quiz[4].question, "Which gas is essential for human respiration?");
    strcpy(quiz[4].answer, "Oxygen");

    strcpy(quiz[5].question, "What element has the highest melting point?");
    strcpy(quiz[5].answer, "Tungsten");

    strcpy(quiz[6].question, "Which element is a noble gas with atomic number 10?");
    strcpy(quiz[6].answer, "Neon");

    strcpy(quiz[7].question, "What is the chemical symbol for Gold?");
    strcpy(quiz[7].answer, "Au");

    strcpy(quiz[8].question, "What element is represented by 'C' in the periodic table?");
    strcpy(quiz[8].answer, "Carbon");

    strcpy(quiz[9].question, "Which element has the atomic number 26?");
    strcpy(quiz[9].answer, "Iron");
}

void shuffleQuiz(QuizQuestion *quiz) {
    srand(time(NULL));
    for (int i = MAX_QUESTIONS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        QuizQuestion temp = quiz[i];
        quiz[i] = quiz[j];
        quiz[j] = temp;
    }
}

void playQuiz(QuizQuestion *quiz) {
    int score = 0;
    char userAnswer[ANSWER_LENGTH];

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked %d questions. Try to answer them correctly!\n\n", MAX_QUESTIONS);

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("Question %d: %s\n", i + 1, quiz[i].question);
        printf("Your answer: ");
        fgets(userAnswer, ANSWER_LENGTH, stdin);
        userAnswer[strcspn(userAnswer, "\n")] = 0; // Remove newline

        if (strcasecmp(userAnswer, quiz[i].answer) == 0) {
            printf("Correct! 🎉\n\n");
            score++;
        } else {
            printf("Incorrect. The correct answer was: %s\n\n", quiz[i].answer);
        }
    }

    displayScore(score);
}

void displayScore(int score) {
    printf("Your final score is: %d out of %d\n", score, MAX_QUESTIONS);
    if (score == MAX_QUESTIONS) {
        printf("Perfect score! You're a Chemistry Master! 🌟\n");
    } else if (score >= MAX_QUESTIONS / 2) {
        printf("Not bad! You have a good grasp of the periodic table.\n");
    } else {
        printf("Keep studying! The periodic table has more to offer!\n");
    }
}