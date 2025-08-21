//GPT-4o-mini DATASET v1.0 Category: Online Examination System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_LENGTH 256

typedef struct {
    char question[MAX_LENGTH];
    char options[4][MAX_LENGTH];
    int answer; // 0: A, 1: B, 2: C, 3: D
} Question;

Question questions[MAX_QUESTIONS];
int question_count = 0;

void load_questions() {
    // Manually adding some questions
    strncpy(questions[0].question, "What is the capital of France?", MAX_LENGTH);
    strncpy(questions[0].options[0], "A. Paris", MAX_LENGTH);
    strncpy(questions[0].options[1], "B. London", MAX_LENGTH);
    strncpy(questions[0].options[2], "C. Berlin", MAX_LENGTH);
    strncpy(questions[0].options[3], "D. Madrid", MAX_LENGTH);
    questions[0].answer = 0;
    question_count++;

    strncpy(questions[1].question, "What is 2 + 2?", MAX_LENGTH);
    strncpy(questions[1].options[0], "A. 3", MAX_LENGTH);
    strncpy(questions[1].options[1], "B. 4", MAX_LENGTH);
    strncpy(questions[1].options[2], "C. 5", MAX_LENGTH);
    strncpy(questions[1].options[3], "D. 6", MAX_LENGTH);
    questions[1].answer = 1;
    question_count++;

    strncpy(questions[2].question, "What is the largest planet?", MAX_LENGTH);
    strncpy(questions[2].options[0], "A. Earth", MAX_LENGTH);
    strncpy(questions[2].options[1], "B. Jupiter", MAX_LENGTH);
    strncpy(questions[2].options[2], "C. Saturn", MAX_LENGTH);
    strncpy(questions[2].options[3], "D. Mars", MAX_LENGTH);
    questions[2].answer = 1;
    question_count++;
}

void display_question(int index) {
    printf("%s\n", questions[index].question);
    for (int i = 0; i < 4; i++) {
        printf("%s\n", questions[index].options[i]);
    }
}

int get_user_answer() {
    char input;
    printf("Enter your answer (A/B/C/D): ");
    scanf(" %c", &input);

    switch(input) {
        case 'A': return 0;
        case 'B': return 1;
        case 'C': return 2;
        case 'D': return 3;
        default: 
            printf("Invalid input, please enter A, B, C, or D.\n");
            return get_user_answer();
    }
}

void start_exam() {
    int score = 0;

    for (int i = 0; i < question_count; i++) {
        display_question(i);
        int answer = get_user_answer();
        if (answer == questions[i].answer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer was %c.\n", 'A' + questions[i].answer);
        }
        printf("\n");
    }

    printf("Exam completed! Your score: %d out of %d\n", score, question_count);
}

int main() {
    printf("Welcome to the Online Examination System\n");
    
    load_questions();
    start_exam();

    return 0;
}