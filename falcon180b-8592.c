//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_OPTIONS 4
#define MAX_ANSWERS 256

typedef struct {
    char question[MAX_QUESTIONS];
    char options[MAX_QUESTIONS][MAX_OPTIONS][MAX_ANSWERS];
    int correct_answer;
} question_t;

void load_questions(question_t* questions) {
    // Load questions from a file or hardcode them here
    strcpy(questions->question, "What is the capital of France? ");
    strcpy(questions->options[0], "Paris");
    strcpy(questions->options[1], "London");
    strcpy(questions->options[2], "Berlin");
    strcpy(questions->options[3], "Madrid");
    questions->correct_answer = 0;

    strcpy(questions->question, "What is the largest ocean? ");
    strcpy(questions->options[0], "Atlantic Ocean");
    strcpy(questions->options[1], "Indian Ocean");
    strcpy(questions->options[2], "Pacific Ocean");
    strcpy(questions->options[3], "Arctic Ocean");
    questions->correct_answer = 2;

    // Add more questions here
}

int main() {
    question_t questions[MAX_QUESTIONS];
    load_questions(questions);

    int num_questions = sizeof(questions) / sizeof(questions[0]);
    int score = 0;

    for (int i = 0; i < num_questions; i++) {
        printf("Question %d: %s\n", i+1, questions[i].question);
        for (int j = 0; j < MAX_OPTIONS; j++) {
            printf("%d. %s\n", j+1, questions[i].options[j]);
        }

        int user_answer;
        scanf("%d", &user_answer);

        if (user_answer == questions[i].correct_answer) {
            score++;
        }
    }

    printf("Your final score is: %d/%d\n", score, num_questions);

    return 0;
}