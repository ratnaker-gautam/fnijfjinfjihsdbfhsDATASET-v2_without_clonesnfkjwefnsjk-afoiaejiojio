//Code Llama-13B DATASET v1.0 Category: Online Examination System ; Style: visionary
// Visionary C Online Examination System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a question
typedef struct {
    char* question;
    char* options[4];
    char* answer;
} Question;

// Structure to represent a student's answer
typedef struct {
    char* answer;
    int correct;
} Answer;

// Function to display a question
void displayQuestion(Question* question) {
    printf("%s\n", question->question);
    for (int i = 0; i < 4; i++) {
        printf("%d. %s\n", i + 1, question->options[i]);
    }
}

// Function to display a student's answer
void displayAnswer(Answer* answer) {
    if (answer->correct) {
        printf("Correct! Your answer was %s\n", answer->answer);
    } else {
        printf("Incorrect. The correct answer was %s\n", answer->answer);
    }
}

// Function to grade a student's answer
void gradeAnswer(Question* question, Answer* answer) {
    if (strcmp(answer->answer, question->answer) == 0) {
        answer->correct = 1;
    } else {
        answer->correct = 0;
    }
}

// Function to display the results
void displayResults(Question* question, Answer* answer) {
    printf("You answered %s\n", answer->answer);
    if (answer->correct) {
        printf("Correct! Your answer was %s\n", answer->answer);
    } else {
        printf("Incorrect. The correct answer was %s\n", question->answer);
    }
}

int main() {
    // Initialize a question
    Question question;
    question.question = "What is the capital of France?";
    question.options[0] = "Paris";
    question.options[1] = "London";
    question.options[2] = "Berlin";
    question.options[3] = "Rome";
    question.answer = "Paris";

    // Initialize a student's answer
    Answer answer;
    answer.answer = "Paris";
    answer.correct = 0;

    // Display the question
    displayQuestion(&question);

    // Display the student's answer
    displayAnswer(&answer);

    // Grade the student's answer
    gradeAnswer(&question, &answer);

    // Display the results
    displayResults(&question, &answer);

    return 0;
}