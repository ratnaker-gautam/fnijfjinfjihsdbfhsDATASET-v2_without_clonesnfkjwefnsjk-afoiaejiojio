//GEMINI-pro DATASET v1.0 Category: Online Examination System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of questions and choices in the exam
#define MAX_QUESTIONS 100
#define MAX_CHOICES 5

// Define the structure of a question
typedef struct {
    char question[256];
    char choices[MAX_CHOICES][256];
    int correct_answer;
} Question;

// Define the structure of an exam
typedef struct {
    Question questions[MAX_QUESTIONS];
    int num_questions;
} Exam;

// Create a new exam
Exam* create_exam() {
    Exam* exam = (Exam*) malloc(sizeof(Exam));
    exam->num_questions = 0;
    return exam;
}

// Add a question to an exam
void add_question(Exam* exam, Question question) {
    exam->questions[exam->num_questions] = question;
    exam->num_questions++;
}

// Load questions from a file into an exam
void load_questions(Exam* exam, char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file) != NULL) {
        // Parse the question
        char* question_text = strtok(line, "|");
        char* choice1 = strtok(NULL, "|");
        char* choice2 = strtok(NULL, "|");
        char* choice3 = strtok(NULL, "|");
        char* choice4 = strtok(NULL, "|");
        char* correct_answer_str = strtok(NULL, "|");

        // Convert the correct answer to an integer
        int correct_answer = atoi(correct_answer_str);

        // Create a question and add it to the exam
        Question question;
        strcpy(question.question, question_text);
        strcpy(question.choices[0], choice1);
        strcpy(question.choices[1], choice2);
        strcpy(question.choices[2], choice3);
        strcpy(question.choices[3], choice4);
        question.correct_answer = correct_answer;
        add_question(exam, question);
    }

    fclose(file);
}

// Print an exam to the console
void print_exam(Exam* exam) {
    for (int i = 0; i < exam->num_questions; i++) {
        Question question = exam->questions[i];
        printf("Question %d:\n", i + 1);
        printf("  %s\n", question.question);
        for (int j = 0; j < MAX_CHOICES; j++) {
            printf("  %d. %s\n", j + 1, question.choices[j]);
        }
    }
}

// Take an exam and return the score
int take_exam(Exam* exam) {
    int score = 0;
    for (int i = 0; i < exam->num_questions; i++) {
        Question question = exam->questions[i];

        // Get the user's answer
        int answer;
        printf("Question %d:\n", i + 1);
        printf("  %s\n", question.question);
        for (int j = 0; j < MAX_CHOICES; j++) {
            printf("  %d. %s\n", j + 1, question.choices[j]);
        }
        printf("Enter your answer: ");
        scanf("%d", &answer);

        // Check if the answer is correct
        if (answer == question.correct_answer) {
            score++;
        }
    }

    return score;
}

// Free the memory allocated for an exam
void free_exam(Exam* exam) {
    free(exam);
}

int main() {
    // Create a new exam
    Exam* exam = create_exam();

    // Load questions from a file into the exam
    load_questions(exam, "questions.txt");

    // Print the exam to the console
    print_exam(exam);

    // Take the exam and get the score
    int score = take_exam(exam);

    // Print the score to the console
    printf("Your score is: %d\n", score);

    // Free the memory allocated for the exam
    free_exam(exam);

    return 0;
}