//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWERS 4

typedef struct {
    char question[100];
    char answers[MAX_ANSWERS][100];
    int correct_answer;
} Question;

typedef struct {
    char name[100];
    int score;
} Student;

int main() {
    // Create the questions.
    Question questions[MAX_QUESTIONS];
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].answers[0], "Paris");
    strcpy(questions[0].answers[1], "London");
    strcpy(questions[0].answers[2], "Rome");
    strcpy(questions[0].answers[3], "Berlin");
    questions[0].correct_answer = 0;

    strcpy(questions[1].question, "What is the largest ocean in the world?");
    strcpy(questions[1].answers[0], "Pacific Ocean");
    strcpy(questions[1].answers[1], "Atlantic Ocean");
    strcpy(questions[1].answers[2], "Indian Ocean");
    strcpy(questions[1].answers[3], "Arctic Ocean");
    questions[1].correct_answer = 0;

    strcpy(questions[2].question, "What is the chemical symbol for gold?");
    strcpy(questions[2].answers[0], "Au");
    strcpy(questions[2].answers[1], "Ag");
    strcpy(questions[2].answers[2], "Cu");
    strcpy(questions[2].answers[3], "Fe");
    questions[2].correct_answer = 0;

    // Get the student's name.
    char name[100];
    printf("Enter your name: ");
    scanf("%s", name);

    // Create the student.
    Student student;
    strcpy(student.name, name);
    student.score = 0;

    // Ask the student the questions.
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        // Print the question.
        printf("%s\n", questions[i].question);

        // Print the answers.
        for (int j = 0; j < MAX_ANSWERS; j++) {
            printf("%d. %s\n", j + 1, questions[i].answers[j]);
        }

        // Get the student's answer.
        int answer;
        printf("Enter your answer: ");
        scanf("%d", &answer);

        // Check if the answer is correct.
        if (answer == questions[i].correct_answer) {
            // Increment the student's score.
            student.score++;
        }
    }

    // Print the student's score.
    printf("Your score is %d\n", student.score);

    return 0;
}