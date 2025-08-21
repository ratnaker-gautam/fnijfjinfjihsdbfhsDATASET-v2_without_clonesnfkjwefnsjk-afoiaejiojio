//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_OPTION_LENGTH 30

typedef struct {
    char question[256];
    char options[4][MAX_OPTION_LENGTH];
    int correctAnswer; // 0-indexed
} Question;

void displayQuestion(Question q) {
    printf("%s\n", q.question);
    for(int i = 0; i < 4; i++) {
        printf("%d. %s\n", i + 1, q.options[i]);
    }
}

int getStudentAnswer() {
    int answer;
    printf("Your answer (1-4): ");
    scanf("%d", &answer);
    return answer - 1; // converting to 0-indexed
}

void evaluateQuiz(Question questions[], int studentAnswers[], int totalQuestions) {
    int score = 0;
    for(int i = 0; i < totalQuestions; i++) {
        if (studentAnswers[i] == questions[i].correctAnswer) {
            score++;
        }
    }
    printf("\nYour score: %d out of %d\n", score, totalQuestions);
    float percentage = (float)score / totalQuestions * 100;
    printf("You scored: %.2f%%\n", percentage);
}

void initializeQuestions(Question questions[]) {
    // Sample questions
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "Berlin");
    strcpy(questions[0].options[1], "Madrid");
    strcpy(questions[0].options[2], "Paris");
    strcpy(questions[0].options[3], "Lisbon");
    questions[0].correctAnswer = 2; // Paris

    strcpy(questions[1].question, "Which planet is known as the Red Planet?");
    strcpy(questions[1].options[0], "Earth");
    strcpy(questions[1].options[1], "Mars");
    strcpy(questions[1].options[2], "Venus");
    strcpy(questions[1].options[3], "Jupiter");
    questions[1].correctAnswer = 1; // Mars

    strcpy(questions[2].question, "Who wrote 'Romeo and Juliet'?");
    strcpy(questions[2].options[0], "Charles Dickens");
    strcpy(questions[2].options[1], "William Shakespeare");
    strcpy(questions[2].options[2], "Mark Twain");
    strcpy(questions[2].options[3], "Jane Austen");
    questions[2].correctAnswer = 1; // Shakespeare

    strcpy(questions[3].question, "What is the largest ocean on Earth?");
    strcpy(questions[3].options[0], "Atlantic Ocean");
    strcpy(questions[3].options[1], "Indian Ocean");
    strcpy(questions[3].options[2], "Arctic Ocean");
    strcpy(questions[3].options[3], "Pacific Ocean");
    questions[3].correctAnswer = 3; // Pacific

    strcpy(questions[4].question, "Which gas do plants absorb?");
    strcpy(questions[4].options[0], "Oxygen");
    strcpy(questions[4].options[1], "Carbon Dioxide");
    strcpy(questions[4].options[2], "Nitrogen");
    strcpy(questions[4].options[3], "Hydrogen");
    questions[4].correctAnswer = 1; // Carbon Dioxide

    // You can add more questions in the same manner...
}

int main() {
    Question questions[MAX_QUESTIONS];
    int studentAnswers[MAX_QUESTIONS];
    int totalQuestions = 5; // adjust this according to the number of initialized questions

    initializeQuestions(questions);

    printf("Welcome to the Online Examination System!\n");
    for(int i = 0; i < totalQuestions; i++) {
        displayQuestion(questions[i]);
        studentAnswers[i] = getStudentAnswer();
    }

    evaluateQuiz(questions, studentAnswers, totalQuestions);
    printf("Thank you for taking the exam!\n");

    return 0;
}