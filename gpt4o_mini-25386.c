//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_OPTIONS 4

// Structure to represent each question
typedef struct {
    char question[256];
    char options[MAX_OPTIONS][100];
    int answer; // Store answer index (0 to MAX_OPTIONS - 1)
} Question;

// Function declarations
void initializeQuestions(Question questions[]);
void conductExam(Question questions[]);
void displayResults(int score);

int main() {
    Question questions[MAX_QUESTIONS];
    initializeQuestions(questions);
    conductExam(questions);
    return 0;
}

// Function to initialize questions and answers
void initializeQuestions(Question questions[]) {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "Berlin");
    strcpy(questions[0].options[1], "Madrid");
    strcpy(questions[0].options[2], "Paris");
    strcpy(questions[0].options[3], "Lisbon");
    questions[0].answer = 2; // Correct answer is 'Paris'

    strcpy(questions[1].question, "What is 2 + 2?");
    strcpy(questions[1].options[0], "3");
    strcpy(questions[1].options[1], "4");
    strcpy(questions[1].options[2], "5");
    strcpy(questions[1].options[3], "6");
    questions[1].answer = 1; // Correct answer is '4'

    strcpy(questions[2].question, "What is the largest planet in our solar system?");
    strcpy(questions[2].options[0], "Earth");
    strcpy(questions[2].options[1], "Mars");
    strcpy(questions[2].options[2], "Jupiter");
    strcpy(questions[2].options[3], "Saturn");
    questions[2].answer = 2; // Correct answer is 'Jupiter'

    strcpy(questions[3].question, "Which element has the chemical symbol 'O'?");
    strcpy(questions[3].options[0], "Gold");
    strcpy(questions[3].options[1], "Oxygen");
    strcpy(questions[3].options[2], "Osmium");
    strcpy(questions[3].options[3], "Hydrogen");
    questions[3].answer = 1; // Correct answer is 'Oxygen'

    strcpy(questions[4].question, "What is the powerhouse of the cell?");
    strcpy(questions[4].options[0], "Nucleus");
    strcpy(questions[4].options[1], "Ribosome");
    strcpy(questions[4].options[2], "Mitochondria");
    strcpy(questions[4].options[3], "Endoplasmic Reticulum");
    questions[4].answer = 2; // Correct answer is 'Mitochondria'
}

// Function to conduct the exam
void conductExam(Question questions[]) {
    int score = 0;
    int userAnswer;

    printf("Welcome to the Online Examination System!\n");
    printf("You will be asked %d questions. Choose the correct option (0 to %d).\n", MAX_QUESTIONS, MAX_OPTIONS - 1);

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printf("\nQuestion %d: %s\n", i + 1, questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%d. %s\n", j, questions[i].options[j]);
        }
        printf("Your answer: ");
        scanf("%d", &userAnswer);

        // Check if the answer is correct
        if (userAnswer == questions[i].answer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer was: %s\n", questions[i].options[questions[i].answer]);
        }
    }

    displayResults(score);
}

// Function to display results
void displayResults(int score) {
    printf("\nExam finished!\n");
    printf("Your score: %d out of %d\n", score, MAX_QUESTIONS);
    float percentage = ((float)score / MAX_QUESTIONS) * 100;
    printf("Percentage: %.2f%%\n", percentage);

    // Provide feedback based on score
    if (percentage == 100) {
        printf("Excellent! You're a genius!\n");
    } else if (percentage >= 75) {
        printf("Well done! You've done great!\n");
    } else if (percentage >= 50) {
        printf("Not bad! You have room for improvement.\n");
    } else {
        printf("Better luck next time! Keep studying!\n");
    }

    printf("Thank you for participating in the Online Examination!\n");
}