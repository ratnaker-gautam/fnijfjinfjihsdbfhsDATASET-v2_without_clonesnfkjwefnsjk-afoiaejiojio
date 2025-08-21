//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define BUFFER_SIZE 100

typedef struct {
    char question[BUFFER_SIZE];
    char options[4][BUFFER_SIZE];
    char answer;
} Question;

void printWelcomeMessage() {
    printf("Welcome to the Online Examination System!\n");
    printf("=========================================\n");
    printf("Please follow the instructions to complete your exam.\n\n");
}

void printQuestion(Question q, int question_number) {
    printf("Question %d: %s\n", question_number + 1, q.question);
    for (int i = 0; i < 4; i++) {
        printf("  %c. %s\n", 'A' + i, q.options[i]);
    }
}

char getStudentAnswer() {
    char answer;
    printf("Your answer (A/B/C/D): ");
    scanf(" %c", &answer);
    answer = toupper(answer);
    return answer;
}

void displayResults(int score) {
    printf("\nYour total score is: %d out of %d\n", score, MAX_QUESTIONS);
    if (score == MAX_QUESTIONS) {
        printf("Excellent! You got a perfect score!\n");
    } else if (score >= MAX_QUESTIONS / 2) {
        printf("Good job! You passed the exam!\n");
    } else {
        printf("Don't worry, keep practicing!\n");
    }
}

void runExam(Question questions[]) {
    int score = 0;
    char answer;

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        printQuestion(questions[i], i);
        answer = getStudentAnswer();
        if (answer == questions[i].answer) {
            printf("Correct!\n\n");
            score++;
        } else {
            printf("Wrong! The correct answer was %c.\n\n", questions[i].answer);
        }
    }
    
    displayResults(score);
}

int main() {
    Question questions[MAX_QUESTIONS] = {
        {
            "What is the capital of France?",
            {"Berlin", "Madrid", "Paris", "Rome"},
            'C'
        },
        {
            "What is 2 + 2?",
            {"3", "4", "2", "5"},
            'B'
        },
        {
            "Which planet is known as the Red Planet?",
            {"Earth", "Jupiter", "Mars", "Venus"},
            'C'
        },
        {
            "What is the largest ocean on Earth?",
            {"Atlantic Ocean", "Indian Ocean", "Arctic Ocean", "Pacific Ocean"},
            'D'
        },
        {
            "What does CPU stand for?",
            {"Central Processing Unit", "Computer Personal Unit", "Central Process Unit", "Computer Processing Unit"},
            'A'
        }
    };

    printWelcomeMessage();
    runExam(questions);

    return 0;
}