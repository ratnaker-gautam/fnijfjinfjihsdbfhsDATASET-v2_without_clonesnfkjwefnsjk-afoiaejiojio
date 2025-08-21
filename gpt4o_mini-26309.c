//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define MAX_OPTION 4
#define MAX_STRING_LENGTH 100

typedef struct {
    char question[MAX_STRING_LENGTH];
    char options[MAX_OPTION][MAX_STRING_LENGTH];
    int answer; // storing the index of the correct option (0-indexed)
} Question;

typedef struct {
    Question questions[MAX_QUESTIONS];
    int total_questions;
} Quiz;

void initializeQuiz(Quiz *quiz) {
    quiz->total_questions = 0;

    // Adding questions
    strcpy(quiz->questions[quiz->total_questions].question, "What is the capital of France?");
    strcpy(quiz->questions[quiz->total_questions].options[0], "Berlin");
    strcpy(quiz->questions[quiz->total_questions].options[1], "Madrid");
    strcpy(quiz->questions[quiz->total_questions].options[2], "Paris");
    strcpy(quiz->questions[quiz->total_questions].options[3], "Rome");
    quiz->questions[quiz->total_questions].answer = 2;
    quiz->total_questions++;

    strcpy(quiz->questions[quiz->total_questions].question, "What is the largest ocean on Earth?");
    strcpy(quiz->questions[quiz->total_questions].options[0], "Atlantic Ocean");
    strcpy(quiz->questions[quiz->total_questions].options[1], "Indian Ocean");
    strcpy(quiz->questions[quiz->total_questions].options[2], "Arctic Ocean");
    strcpy(quiz->questions[quiz->total_questions].options[3], "Pacific Ocean");
    quiz->questions[quiz->total_questions].answer = 3;
    quiz->total_questions++;

    strcpy(quiz->questions[quiz->total_questions].question, "What is the powerhouse of the cell?");
    strcpy(quiz->questions[quiz->total_questions].options[0], "Nucleus");
    strcpy(quiz->questions[quiz->total_questions].options[1], "Mitochondria");
    strcpy(quiz->questions[quiz->total_questions].options[2], "Ribosome");
    strcpy(quiz->questions[quiz->total_questions].options[3], "Endoplasmic Reticulum");
    quiz->questions[quiz->total_questions].answer = 1;
    quiz->total_questions++;

    // Add more questions as needed
}

void displayQuestion(Question *q) {
    printf("%s\n", q->question);
    for (int i = 0; i < MAX_OPTION; i++) {
        printf("%d. %s\n", i + 1, q->options[i]);
    }
}

void takeExam(Quiz *quiz) {
    int score = 0;
    int userAnswer;

    printf("Welcome to the C Online Examination System!\n\n");
    
    for (int i = 0; i < quiz->total_questions; i++) {
        displayQuestion(&quiz->questions[i]);
        printf("Your answer (1-%d): ", MAX_OPTION);
        scanf("%d", &userAnswer);

        if (userAnswer - 1 == quiz->questions[i].answer) {
            printf("Correct Answer!\n\n");
            score++;
        } else {
            printf("Wrong Answer! The correct answer is: %s\n\n", quiz->questions[i].options[quiz->questions[i].answer]);
        }
    }

    printf("Exam Finished! Your score is: %d out of %d\n", score, quiz->total_questions);
}

void displayInstructions() {
    printf("Instructions:\n");
    printf("1. You will be asked a series of multiple-choice questions.\n");
    printf("2. For each question, enter the number corresponding to your answer.\n");
    printf("3. At the end of the quiz, your score will be shown.\n\n");
}

int main() {
    Quiz quiz;
    initializeQuiz(&quiz);
    displayInstructions();
    takeExam(&quiz);
    return 0;
}