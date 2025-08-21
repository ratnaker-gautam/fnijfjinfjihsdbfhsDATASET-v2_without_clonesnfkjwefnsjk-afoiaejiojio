//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define NUM_QUESTIONS 10
#define NUM_ANSWERS 4

typedef struct {
    char question[100];
    int correct_answer;
    char answers[NUM_ANSWERS][100];
} Question;

void generate_question(Question *q) {
    int i;
    srand(time(NULL));
    q->correct_answer = rand() % NUM_ANSWERS;
    for (i = 0; i < NUM_ANSWERS; i++) {
        if (i == q->correct_answer) {
            strcpy(q->answers[i], "Correct Answer");
        } else {
            strcpy(q->answers[i], "Incorrect Answer");
        }
    }
}

int main() {
    int i, score = 0;
    Question questions[NUM_QUESTIONS];

    printf("Welcome to the Post-Apocalyptic Online Examination System!\n");
    printf("Please answer the following %d questions:\n", NUM_QUESTIONS);

    for (i = 0; i < NUM_QUESTIONS; i++) {
        generate_question(&questions[i]);
        printf("Question %d: %s\n", i+1, questions[i].question);
        for (int j = 0; j < NUM_ANSWERS; j++) {
            printf("%d. %s\n", j+1, questions[i].answers[j]);
        }
        int user_answer;
        scanf("%d", &user_answer);
        if (user_answer == questions[i].correct_answer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect.\n");
        }
    }

    printf("Your final score is: %d/%d\n", score, NUM_QUESTIONS);

    return 0;
}