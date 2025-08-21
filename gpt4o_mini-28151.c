//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 10
#define MAX_OPTION_LENGTH 100
#define MAX_NAME_LENGTH 50
#define TIME_LIMIT 60 // seconds

struct Question {
    char question[MAX_OPTION_LENGTH];
    char options[4][MAX_OPTION_LENGTH];
    int correctAnswerIndex;
};

struct Exam {
    struct Question questions[MAX_QUESTIONS];
    int totalQuestions;
};

// Function prototypes
void initializeExam(struct Exam *exam);
void startExam(struct Exam *exam);
void displayQuestions(struct Exam *exam);
void evaluateAnswers(struct Exam *exam, int *answers, int totalAnswers);
void startTimer();

int main() {
    struct Exam exam;

    printf("Welcome to the Paranoid Online Examination System!\n");
    initializeExam(&exam);
    
    startExam(&exam);

    return 0;
}

void initializeExam(struct Exam *exam) {
    exam->totalQuestions = 5;

    strcpy(exam->questions[0].question, "What is the capital of France?");
    strcpy(exam->questions[0].options[0], "1. Berlin");
    strcpy(exam->questions[0].options[1], "2. Paris");
    strcpy(exam->questions[0].options[2], "3. Rome");
    strcpy(exam->questions[0].options[3], "4. Madrid");
    exam->questions[0].correctAnswerIndex = 1;

    strcpy(exam->questions[1].question, "Which planet is known as the Red Planet?");
    strcpy(exam->questions[1].options[0], "1. Earth");
    strcpy(exam->questions[1].options[1], "2. Mars");
    strcpy(exam->questions[1].options[2], "3. Venus");
    strcpy(exam->questions[1].options[3], "4. Jupiter");
    exam->questions[1].correctAnswerIndex = 1;

    strcpy(exam->questions[2].question, "What is the largest mammal in the world?");
    strcpy(exam->questions[2].options[0], "1. Elephant");
    strcpy(exam->questions[2].options[1], "2. Blue Whale");
    strcpy(exam->questions[2].options[2], "3. Giraffe");
    strcpy(exam->questions[2].options[3], "4. Great White Shark");
    exam->questions[2].correctAnswerIndex = 1;

    strcpy(exam->questions[3].question, "Who wrote 'Hamlet'?");
    strcpy(exam->questions[3].options[0], "1. Charles Dickens");
    strcpy(exam->questions[3].options[1], "2. William Shakespeare");
    strcpy(exam->questions[3].options[2], "3. Mark Twain");
    strcpy(exam->questions[3].options[3], "4. Ernest Hemingway");
    exam->questions[3].correctAnswerIndex = 1;

    strcpy(exam->questions[4].question, "What is the smallest prime number?");
    strcpy(exam->questions[4].options[0], "1. 1");
    strcpy(exam->questions[4].options[1], "2. 2");
    strcpy(exam->questions[4].options[2], "3. 3");
    strcpy(exam->questions[4].options[3], "4. 4");
    exam->questions[4].correctAnswerIndex = 1;
}

void startExam(struct Exam *exam) {
    int answers[MAX_QUESTIONS] = {0};
    int i;

    displayQuestions(exam);
    
    startTimer();

    printf("\nPlease enter your answers (1 to 4): \n");
    for (i = 0; i < exam->totalQuestions; i++) {
        int answer;
        printf("Answer for Question %d: ", i + 1);
        scanf("%d", &answer);
        answers[i] = answer - 1; // Convert to 0-based index
    }

    evaluateAnswers(exam, answers, exam->totalQuestions);
}

void displayQuestions(struct Exam *exam) {
    printf("\nYou have %d questions to answer.\n", exam->totalQuestions);
    
    for (int i = 0; i < exam->totalQuestions; i++) {
        printf("\nQuestion %d: %s\n", i + 1, exam->questions[i].question);
        for (int j = 0; j < 4; j++) {
            printf("%s\n", exam->questions[i].options[j]);
        }
    }
}

void evaluateAnswers(struct Exam *exam, int *answers, int totalAnswers) {
    int score = 0;

    for (int i = 0; i < totalAnswers; i++) {
        if (answers[i] == exam->questions[i].correctAnswerIndex) {
            score++;
        }
    }

    printf("\nYour score: %d out of %d\n", score, totalAnswers);
}

void startTimer() {
    printf("The timer has started! You have %d seconds to complete the exam.\n", TIME_LIMIT);
    time_t startTime = time(NULL);
    
    while (1) {
        if (difftime(time(NULL), startTime) >= TIME_LIMIT) {
            printf("\nTime is up! The exam is over.\n");
            exit(0);
        }
    }
}