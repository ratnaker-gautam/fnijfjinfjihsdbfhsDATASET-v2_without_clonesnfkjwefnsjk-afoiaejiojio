//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Question {
    char questionText[256];
    char options[4][100];
    int correctAnswer; // 0-indexed
} Question;

void displayQuestion(Question q, int qNumber) {
    printf("Question %d: %s\n", qNumber + 1, q.questionText);
    for (int i = 0; i < 4; i++) {
        printf("%d. %s\n", i + 1, q.options[i]);
    }
}

int askQuestion(Question q, int qNumber) {
    displayQuestion(q, qNumber);
    int answer;
    printf("Your answer (1-4): ");
    scanf("%d", &answer);
    return (answer - 1 == q.correctAnswer) ? 1 : 0;
}

int quiz(Question questions[], int totalQuestions, int currentQuestion, int score) {
    if (currentQuestion >= totalQuestions) {
        printf("Quiz finished! Your score: %d out of %d\n", score, totalQuestions);
        return score;
    }

    score += askQuestion(questions[currentQuestion], currentQuestion);
    return quiz(questions, totalQuestions, currentQuestion + 1, score);
}

void displayInstructions() {
    printf("Welcome to the Online Examination System!\n");
    printf("You will be presented with several questions.\n");
    printf("Your task is to answer each question correctly.\n");
    printf("Good luck!\n\n");
}

int main() {
    Question questions[3];

    // Initialize questions
    strcpy(questions[0].questionText, "What is the capital of France?");
    strcpy(questions[0].options[0], "Berlin");
    strcpy(questions[0].options[1], "Madrid");
    strcpy(questions[0].options[2], "Paris");
    strcpy(questions[0].options[3], "Lisbon");
    questions[0].correctAnswer = 2;

    strcpy(questions[1].questionText, "What is 2 + 2?");
    strcpy(questions[1].options[0], "3");
    strcpy(questions[1].options[1], "4");
    strcpy(questions[1].options[2], "5");
    strcpy(questions[1].options[3], "6");
    questions[1].correctAnswer = 1;

    strcpy(questions[2].questionText, "Which planet is known as the Red Planet?");
    strcpy(questions[2].options[0], "Earth");
    strcpy(questions[2].options[1], "Mars");
    strcpy(questions[2].options[2], "Jupiter");
    strcpy(questions[2].options[3], "Saturn");
    questions[2].correctAnswer = 1;

    displayInstructions();
    int score = quiz(questions, 3, 0, 0);

    return 0;
}