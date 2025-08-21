//Falcon-180B DATASET v1.0 Category: Online Examination System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_QUESTIONS 100
#define MAX_ANSWERS 4
#define MAX_OPTIONS 4
#define MAX_LENGTH 100
#define PASS_MARK 70

typedef struct {
    char question[MAX_LENGTH];
    char answer[MAX_ANSWERS][MAX_LENGTH];
    int correct_answer;
} Question;

Question questions[MAX_QUESTIONS];
int num_questions = 0;

void add_question(char *question, char *answer, int correct_answer) {
    strncpy(questions[num_questions].question, question, MAX_LENGTH);
    strncpy(questions[num_questions].answer[0], answer, MAX_LENGTH);
    questions[num_questions].correct_answer = correct_answer;
    num_questions++;
}

int main() {
    srand(time(NULL));
    int score = 0;
    int i;

    add_question("What is the capital of France? ", "Paris", 0);
    add_question("What is the largest country in the world? ", "Russia", 1);
    add_question("What is the tallest animal in the world? ", "Giraffe", 2);
    add_question("What is the smallest country in the world? ", "Vatican City", 3);

    printf("Welcome to the Online Examination System\n");
    printf("You will be asked %d questions\n", num_questions);
    printf("You need a score of at least %d to pass\n", PASS_MARK * num_questions);

    for (i = 0; i < num_questions; i++) {
        int correct_answers = 0;
        int user_answer;

        printf("\nQuestion %d:\n%s\n", i+1, questions[i].question);

        for (int j = 0; j < MAX_ANSWERS; j++) {
            printf("%d. %s\n", j+1, questions[i].answer[j]);
        }

        scanf("%d", &user_answer);

        if (user_answer <= 0 || user_answer > MAX_ANSWERS) {
            printf("Invalid answer\n");
            continue;
        }

        if (user_answer == questions[i].correct_answer) {
            printf("Correct\n");
            score++;
        } else {
            printf("Incorrect\n");
        }
    }

    printf("\nYour final score is: %d out of %d\n", score, PASS_MARK * num_questions);

    return 0;
}