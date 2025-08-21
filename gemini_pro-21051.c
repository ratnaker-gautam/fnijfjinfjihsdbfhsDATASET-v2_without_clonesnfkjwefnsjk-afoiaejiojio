//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The maximum number of questions in the exam
#define MAX_QUESTIONS 100

// The maximum length of a question
#define MAX_QUESTION_LENGTH 256

// The maximum number of choices for a question
#define MAX_CHOICES 4

// The maximum length of a choice
#define MAX_CHOICE_LENGTH 256

// The structure of a question
typedef struct {
    char question[MAX_QUESTION_LENGTH];
    char choices[MAX_CHOICES][MAX_CHOICE_LENGTH];
    int correct_answer;
} Question;

// The structure of an exam
typedef struct {
    Question questions[MAX_QUESTIONS];
    int num_questions;
} Exam;

// Create a new exam
Exam* create_exam() {
    Exam* exam = malloc(sizeof(Exam));
    exam->num_questions = 0;
    return exam;
}

// Add a question to an exam
void add_question(Exam* exam, Question question) {
    if (exam->num_questions < MAX_QUESTIONS) {
        exam->questions[exam->num_questions++] = question;
    }
}

// Get a question from an exam
Question get_question(Exam* exam, int index) {
    if (index >= 0 && index < exam->num_questions) {
        return exam->questions[index];
    } else {
        printf("Invalid question index %d\n", index);
        exit(1);
    }
}

// Print an exam
void print_exam(Exam* exam) {
    for (int i = 0; i < exam->num_questions; i++) {
        Question question = get_question(exam, i);
        printf("Question %d: %s\n", i + 1, question.question);
        for (int j = 0; j < MAX_CHOICES; j++) {
            printf("    %d. %s\n", j + 1, question.choices[j]);
        }
    }
}

// Take an exam
int take_exam(Exam* exam) {
    int score = 0;
    for (int i = 0; i < exam->num_questions; i++) {
        Question question = get_question(exam, i);
        int answer;
        printf("Question %d: %s\n", i + 1, question.question);
        for (int j = 0; j < MAX_CHOICES; j++) {
            printf("    %d. %s\n", j + 1, question.choices[j]);
        }
        printf("Your answer: ");
        scanf("%d", &answer);
        if (answer == question.correct_answer) {
            score++;
        }
    }
    return score;
}

// Destroy an exam
void destroy_exam(Exam* exam) {
    free(exam);
}

int main() {
    // Create a new exam
    Exam* exam = create_exam();

    // Add some questions to the exam
    Question question1 = {"Who is the president of the United States?", {"Joe Biden", "Donald Trump", "Barack Obama", "George W. Bush"}, 0};
    add_question(exam, question1);
    Question question2 = {"What is the capital of France?", {"Paris", "London", "Rome", "Berlin"}, 0};
    add_question(exam, question2);
    Question question3 = {"What is the largest ocean in the world?", {"Pacific Ocean", "Atlantic Ocean", "Indian Ocean", "Arctic Ocean"}, 0};
    add_question(exam, question3);

    // Print the exam
    print_exam(exam);

    // Take the exam
    int score = take_exam(exam);

    // Print the score
    printf("Your score is %d\n", score);

    // Destroy the exam
    destroy_exam(exam);

    return 0;
}