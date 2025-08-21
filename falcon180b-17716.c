//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWER_LENGTH 100

struct question {
    char question[MAX_ANSWER_LENGTH];
    char correct_answer[MAX_ANSWER_LENGTH];
};

void generate_questions(struct question questions[], int num_questions) {
    for (int i = 0; i < num_questions; i++) {
        int rand_index = rand() % 4;
        switch (rand_index) {
            case 0:
                strcpy(questions[i].question, "What is the capital of France?");
                strcpy(questions[i].correct_answer, "Paris");
                break;
            case 1:
                strcpy(questions[i].question, "Who wrote the book 'To Kill a Mockingbird'?");
                strcpy(questions[i].correct_answer, "Harper Lee");
                break;
            case 2:
                strcpy(questions[i].question, "What is the tallest animal in the world?");
                strcpy(questions[i].correct_answer, "Giraffe");
                break;
            case 3:
                strcpy(questions[i].question, "What is the smallest country in the world?");
                strcpy(questions[i].correct_answer, "Vatican City");
                break;
        }
    }
}

int main() {
    srand(time(NULL));
    int num_questions = 5;
    struct question questions[MAX_QUESTIONS];
    generate_questions(questions, num_questions);

    int score = 0;
    for (int i = 0; i < num_questions; i++) {
        printf("Question %d: %s\n", i+1, questions[i].question);
        char answer[MAX_ANSWER_LENGTH];
        scanf("%s", answer);
        if (strcmp(answer, questions[i].correct_answer) == 0) {
            score++;
        }
    }

    printf("Your final score is: %d out of %d\n", score, num_questions);

    return 0;
}