//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 5
#define MAX_OPTIONS 4

typedef struct {
    char question[256];
    char options[MAX_OPTIONS][256];
    int correct_answer; // index of the correct answer
} Question;

typedef struct {
    Question questions[MAX_QUESTIONS];
    int answers[MAX_QUESTIONS];
} Exam;

void initialize_exam(Exam *exam);
void take_exam(Exam *exam, int question_index);
void review_exam(Exam *exam, int question_index);
void submit_exam(Exam *exam);
void results(Exam *exam);
void display_question(Question *question, int index);

int main() {
    Exam exam;
    initialize_exam(&exam);
    take_exam(&exam, 0);
    return 0;
}

void initialize_exam(Exam *exam) {
    strcpy(exam->questions[0].question, "What is the capital of France?");
    strcpy(exam->questions[0].options[0], "Berlin");
    strcpy(exam->questions[0].options[1], "Madrid");
    strcpy(exam->questions[0].options[2], "Paris");
    strcpy(exam->questions[0].options[3], "Lisbon");
    exam->questions[0].correct_answer = 2;  // Paris

    strcpy(exam->questions[1].question, "Which language is primarily spoken in Brazil?");
    strcpy(exam->questions[1].options[0], "Spanish");
    strcpy(exam->questions[1].options[1], "French");
    strcpy(exam->questions[1].options[2], "Portuguese");
    strcpy(exam->questions[1].options[3], "English");
    exam->questions[1].correct_answer = 2;  // Portuguese

    strcpy(exam->questions[2].question, "What is the tallest mountain in the world?");
    strcpy(exam->questions[2].options[0], "K2");
    strcpy(exam->questions[2].options[1], "Kangchenjunga");
    strcpy(exam->questions[2].options[2], "Mount Everest");
    strcpy(exam->questions[2].options[3], "Lhotse");
    exam->questions[2].correct_answer = 2;  // Mount Everest

    strcpy(exam->questions[3].question, "Which planet is known as the Red Planet?");
    strcpy(exam->questions[3].options[0], "Venus");
    strcpy(exam->questions[3].options[1], "Mars");
    strcpy(exam->questions[3].options[2], "Jupiter");
    strcpy(exam->questions[3].options[3], "Saturn");
    exam->questions[3].correct_answer = 1;  // Mars

    strcpy(exam->questions[4].question, "What is the chemical symbol for Gold?");
    strcpy(exam->questions[4].options[0], "Au");
    strcpy(exam->questions[4].options[1], "Ag");
    strcpy(exam->questions[4].options[2], "Fe");
    strcpy(exam->questions[4].options[3], "Pb");
    exam->questions[4].correct_answer = 0;  // Au

    memset(exam->answers, -1, sizeof(exam->answers)); // Initialize answers to -1 (not answered)
}

void take_exam(Exam *exam, int question_index) {
    if (question_index >= MAX_QUESTIONS) {
        review_exam(exam, 0);  // Start reviewing if all questions are answered
        return;
    }
    display_question(&exam->questions[question_index], question_index);
    
    printf("Select your answer (0-3): ");
    scanf("%d", &exam->answers[question_index]);
    
    if (exam->answers[question_index] < 0 || exam->answers[question_index] > 3) {
        printf("Invalid answer. Please try again.\n");
        take_exam(exam, question_index);  // Retry the same question if invalid answer
    } else {
        take_exam(exam, question_index + 1);  // Move to the next question
    }
}

void review_exam(Exam *exam, int question_index) {
    if (question_index >= MAX_QUESTIONS) {
        submit_exam(exam);  // Submit the exam after reviewing all questions
        return;
    }
    
    printf("Reviewing Question %d. Your answer: %d\n", question_index + 1, exam->answers[question_index]);
    display_question(&exam->questions[question_index], question_index);
    
    printf("Would you like to change your answer? (1 for Yes, 0 for No): ");
    int change;
    scanf("%d", &change);
    
    if (change == 1) {
        printf("Select your new answer (0-3): ");
        scanf("%d", &exam->answers[question_index]);
    }
    
    review_exam(exam, question_index + 1);  // Review the next question
}

void submit_exam(Exam *exam) {
    printf("Exam submitted. Here are your results:\n");
    results(exam);
}

void results(Exam *exam) {
    int score = 0;
    for (int i = 0; i < MAX_QUESTIONS; i++) {
        if (exam->answers[i] == exam->questions[i].correct_answer) {
            score++;
        }
    }
    printf("You scored %d out of %d.\n", score, MAX_QUESTIONS);
}

void display_question(Question *question, int index) {
    printf("Question %d: %s\n", index + 1, question->question);
    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("%d. %s\n", i, question->options[i]);
    }
}