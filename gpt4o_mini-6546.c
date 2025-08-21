//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTION_LENGTH 50

typedef struct {
    char question[255];
    char options[4][MAX_OPTION_LENGTH];
    int answer; // Index of the correct option
} Question;

typedef struct {
    Question questions[MAX_QUESTIONS];
    int totalQuestions;
} Exam;

void initializeExam(Exam *exam) {
    exam->totalQuestions = 0;
    // Adding sample questions to the exam
    strcpy(exam->questions[0].question, "What is the capital of France?");
    strcpy(exam->questions[0].options[0], "Berlin");
    strcpy(exam->questions[0].options[1], "Madrid");
    strcpy(exam->questions[0].options[2], "Paris");
    strcpy(exam->questions[0].options[3], "Rome");
    exam->questions[0].answer = 2;
    
    strcpy(exam->questions[1].question, "What is the largest planet in our Solar System?");
    strcpy(exam->questions[1].options[0], "Earth");
    strcpy(exam->questions[1].options[1], "Jupiter");
    strcpy(exam->questions[1].options[2], "Mars");
    strcpy(exam->questions[1].options[3], "Saturn");
    exam->questions[1].answer = 1;

    exam->totalQuestions = 2; // Update total questions
}

void displayQuestion(Question *question, int questionNumber) {
    printf("Question %d: %s\n", questionNumber + 1, question->question);
    for (int i = 0; i < 4; i++) {
        printf("%d. %s\n", i + 1, question->options[i]);
    }
}

int getAnswer() {
    int choice;
    printf("Your answer (1-4): ");
    while (1) {
        scanf("%d", &choice);
        if (choice >= 1 && choice <= 4) {
            return choice - 1; // Adjust for index
        } else {
            printf("Invalid choice. Please enter a number between 1 and 4: ");
        }
    }
}

void startExam(Exam *exam) {
    int score = 0;
    printf("\nStarting your exam! Good luck!\n");

    for (int i = 0; i < exam->totalQuestions; i++) {
        displayQuestion(&exam->questions[i], i);
        int userAnswer = getAnswer();
        if (userAnswer == exam->questions[i].answer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer was: %d. %s\n", exam->questions[i].answer + 1, exam->questions[i].options[exam->questions[i].answer]);
        }
    }

    printf("\nExam finished! Your score: %d out of %d\n", score, exam->totalQuestions);
}

int main() {
    Exam exam;
    initializeExam(&exam);
    
    startExam(&exam);

    printf("Thank you for taking the exam. Have a great day!\n");
    return 0;
}