//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of questions and choices
#define MAX_QUESTIONS 100
#define MAX_CHOICES 4

// Define the structure of a question
typedef struct question {
    char question[256];
    char choices[MAX_CHOICES][64];
    int correct_answer;
} question;

// Define the structure of an exam
typedef struct exam {
    char name[64];
    int num_questions;
    question questions[MAX_QUESTIONS];
} exam;

// Create a new exam
exam create_exam() {
    exam e;
    strcpy(e.name, "");
    e.num_questions = 0;
    return e;
}

// Add a question to an exam
void add_question(exam *e, char *question, char **choices, int correct_answer) {
    strcpy(e->questions[e->num_questions].question, question);
    for (int i = 0; i < MAX_CHOICES; i++) {
        strcpy(e->questions[e->num_questions].choices[i], choices[i]);
    }
    e->questions[e->num_questions].correct_answer = correct_answer;
    e->num_questions++;
}

// Print an exam
void print_exam(exam e) {
    printf("Exam: %s\n", e.name);
    for (int i = 0; i < e.num_questions; i++) {
        printf("%d. %s\n", i + 1, e.questions[i].question);
        for (int j = 0; j < MAX_CHOICES; j++) {
            printf("    %c. %s\n", j + 'A', e.questions[i].choices[j]);
        }
    }
}

// Grade an exam
int grade_exam(exam e, int *answers) {
    int score = 0;
    for (int i = 0; i < e.num_questions; i++) {
        if (answers[i] == e.questions[i].correct_answer) {
            score++;
        }
    }
    return score;
}

// Main function
int main() {
    // Create a new exam
    exam e = create_exam();

    // Add some questions to the exam
    add_question(&e, "What is the capital of France?", (char *[]){"Paris", "London", "Berlin", "Rome"}, 0);
    add_question(&e, "What is the largest ocean in the world?", (char *[]){"Atlantic Ocean", "Pacific Ocean", "Indian Ocean", "Arctic Ocean"}, 1);
    add_question(&e, "What is the chemical symbol for gold?", (char *[]){"Au", "Ag", "Cu", "Fe"}, 0);

    // Print the exam
    print_exam(e);

    // Get the answers from the user
    int answers[MAX_QUESTIONS];
    for (int i = 0; i < e.num_questions; i++) {
        printf("What is the answer to question %d? ", i + 1);
        scanf("%d", &answers[i]);
    }

    // Grade the exam
    int score = grade_exam(e, answers);

    // Print the score
    printf("Your score is %d out of %d\n", score, e.num_questions);

    return 0;
}