//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define MAX_OPTIONS 4

typedef struct {
    char question[256];
    char options[MAX_OPTIONS][100];
    int correctAnswer;
} Question;

typedef struct {
    int totalQuestions;
    int score;
    Question questions[MAX_QUESTIONS];
} Exam;

void initializeExam(Exam *exam) {
    exam->totalQuestions = 5;
    exam->score = 0;

    strcpy(exam->questions[0].question, "What is the capital of France?");
    strcpy(exam->questions[0].options[0], "Berlin");
    strcpy(exam->questions[0].options[1], "London");
    strcpy(exam->questions[0].options[2], "Paris");
    strcpy(exam->questions[0].options[3], "Madrid");
    exam->questions[0].correctAnswer = 2;

    strcpy(exam->questions[1].question, "Which planet is known as the Red Planet?");
    strcpy(exam->questions[1].options[0], "Earth");
    strcpy(exam->questions[1].options[1], "Jupiter");
    strcpy(exam->questions[1].options[2], "Mars");
    strcpy(exam->questions[1].options[3], "Saturn");
    exam->questions[1].correctAnswer = 2;

    strcpy(exam->questions[2].question, "Who wrote 'Romeo and Juliet'?");
    strcpy(exam->questions[2].options[0], "Charles Dickens");
    strcpy(exam->questions[2].options[1], "William Shakespeare");
    strcpy(exam->questions[2].options[2], "Mark Twain");
    strcpy(exam->questions[2].options[3], "J.K. Rowling");
    exam->questions[2].correctAnswer = 1;

    strcpy(exam->questions[3].question, "Which element has the chemical symbol He?");
    strcpy(exam->questions[3].options[0], "Hydrogen");
    strcpy(exam->questions[3].options[1], "Helium");
    strcpy(exam->questions[3].options[2], "Lithium");
    strcpy(exam->questions[3].options[3], "Beryllium");
    exam->questions[3].correctAnswer = 1;

    strcpy(exam->questions[4].question, "What is the largest ocean on Earth?");
    strcpy(exam->questions[4].options[0], "Atlantic Ocean");
    strcpy(exam->questions[4].options[1], "Indian Ocean");
    strcpy(exam->questions[4].options[2], "Arctic Ocean");
    strcpy(exam->questions[4].options[3], "Pacific Ocean");
    exam->questions[4].correctAnswer = 3;
}

void takeExam(Exam *exam) {
    int answer;
    
    for (int i = 0; i < exam->totalQuestions; i++) {
        printf("Q%d: %s\n", i + 1, exam->questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("\t%d. %s\n", j + 1, exam->questions[i].options[j]);
        }
        printf("Your answer: ");
        scanf("%d", &answer);
        
        if (answer - 1 == exam->questions[i].correctAnswer) {
            exam->score++;
            printf("Correct!\n\n");
        } else {
            printf("Wrong! The correct answer was: %s\n\n", 
                exam->questions[i].options[exam->questions[i].correctAnswer]);
        }
    }
}

void displayResult(Exam *exam) {
    printf("You've completed the exam!\n");
    printf("Your score: %d out of %d\n", exam->score, exam->totalQuestions);
}

int main() {
    Exam exam;
    initializeExam(&exam);

    printf("***** Welcome to the Online Examination System *****\n");
    printf("You will be presented with a set of multiple-choice questions.\n");
    printf("Good luck!\n\n");

    takeExam(&exam);
    displayResult(&exam);

    printf("Thank you for participating! Your knowledge is truly futuristic!\n");

    return 0;
}