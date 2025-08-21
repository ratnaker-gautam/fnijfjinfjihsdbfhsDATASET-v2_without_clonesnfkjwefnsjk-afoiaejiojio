//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define QUESTION_LENGTH 100
#define ANSWER_LENGTH 20

typedef struct {
    char question[QUESTION_LENGTH];
    char answer[ANSWER_LENGTH];
} QuizQuestion;

void initializeQuestions(QuizQuestion questions[]) {
    strcpy(questions[0].question, "What is the chemical symbol for Hydrogen?");
    strcpy(questions[0].answer, "H");

    strcpy(questions[1].question, "What is the chemical symbol for Helium?");
    strcpy(questions[1].answer, "He");

    strcpy(questions[2].question, "What is the chemical symbol for Lithium?");
    strcpy(questions[2].answer, "Li");

    strcpy(questions[3].question, "What is the chemical symbol for Beryllium?");
    strcpy(questions[3].answer, "Be");

    strcpy(questions[4].question, "What is the chemical symbol for Boron?");
    strcpy(questions[4].answer, "B");

    strcpy(questions[5].question, "What is the chemical symbol for Carbon?");
    strcpy(questions[5].answer, "C");

    strcpy(questions[6].question, "What is the chemical symbol for Nitrogen?");
    strcpy(questions[6].answer, "N");

    strcpy(questions[7].question, "What is the chemical symbol for Oxygen?");
    strcpy(questions[7].answer, "O");

    strcpy(questions[8].question, "What is the chemical symbol for Fluorine?");
    strcpy(questions[8].answer, "F");

    strcpy(questions[9].question, "What is the chemical symbol for Neon?");
    strcpy(questions[9].answer, "Ne");
}

void shuffleQuestions(QuizQuestion questions[], int n) {
    srand(time(NULL));  // Seed for randomness
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        QuizQuestion temp = questions[i];
        questions[i] = questions[j];
        questions[j] = temp;
    }
}

int askQuizQuestions(QuizQuestion questions[], int n) {
    char userAnswer[ANSWER_LENGTH];
    int score = 0;

    for (int i = 0; i < n; i++) {
        printf("Question %d: %s\n", i + 1, questions[i].question);
        printf("Your answer: ");
        fgets(userAnswer, ANSWER_LENGTH, stdin);
        // Remove trailing newline
        userAnswer[strcspn(userAnswer, "\n")] = '\0';

        if (strcasecmp(userAnswer, questions[i].answer) == 0) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Oops! The correct answer is: %s\n", questions[i].answer);
        }
        printf("\n");
    }

    return score;
}

void displayResults(int score, int total) {
    printf("You've completed the quiz!\n");
    printf("Your score: %d out of %d\n", score, total);
    if (score == total) {
        printf("Fantastic! You're a periodic table master!\n");
    } else if (score >= total / 2) {
        printf("Good job! You have good knowledge of the periodic table!\n");
    } else {
        printf("Keep learning! The periodic table has much to offer!\n");
    }
}

int main() {
    QuizQuestion questions[MAX_QUESTIONS];
    initializeQuestions(questions);
    shuffleQuestions(questions, MAX_QUESTIONS);

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("Let's test your knowledge about chemical elements!\n\n");

    int score = askQuizQuestions(questions, MAX_QUESTIONS);
    displayResults(score, MAX_QUESTIONS);

    printf("Thanks for playing! Have a great day!\n");
    return 0;
}