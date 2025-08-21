//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Question {
    char question[256];
    char options[4][64];
    int correct_answer;
};

struct Exam {
    char name[64];
    int num_questions;
    struct Question questions[100];
};

int main() {
    // Create a new exam
    struct Exam exam;
    strcpy(exam.name, "C Online Examination");
    exam.num_questions = 10;

    // Add questions to the exam
    strcpy(exam.questions[0].question, "Which of the following is a valid data type in C?");
    strcpy(exam.questions[0].options[0], "int");
    strcpy(exam.questions[0].options[1], "float");
    strcpy(exam.questions[0].options[2], "double");
    strcpy(exam.questions[0].options[3], "All of the above");
    exam.questions[0].correct_answer = 3;

    strcpy(exam.questions[1].question, "What is the output of the following C code?");
    strcpy(exam.questions[1].options[0], "10");
    strcpy(exam.questions[1].options[1], "20");
    strcpy(exam.questions[1].options[2], "30");
    strcpy(exam.questions[1].options[3], "40");
    exam.questions[1].correct_answer = 2;

    // ... Add more questions

    // Start the exam
    int score = 0;
    for (int i = 0; i < exam.num_questions; i++) {
        // Print the question
        printf("%s\n", exam.questions[i].question);

        // Print the options
        for (int j = 0; j < 4; j++) {
            printf("%d. %s\n", j + 1, exam.questions[i].options[j]);
        }

        // Get the user's answer
        int answer;
        printf("Enter your answer: ");
        scanf("%d", &answer);

        // Check if the answer is correct
        if (answer == exam.questions[i].correct_answer) {
            score++;
        }
    }

    // Print the score
    printf("Your score is %d out of %d\n", score, exam.num_questions);

    return 0;
}