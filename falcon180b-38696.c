//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define NUM_QUESTIONS 10
#define NUM_ANSWERS 4

struct question {
    char *question;
    int answer;
};

struct element {
    char *name;
    char *symbol;
    int atomic_number;
};

struct question quiz_questions[NUM_QUESTIONS];
struct element periodic_table[NUM_ELEMENTS];

void init_quiz_questions() {
    int i;

    for (i = 0; i < NUM_QUESTIONS; i++) {
        quiz_questions[i].question = malloc(100 * sizeof(char));
        quiz_questions[i].answer = rand() % NUM_ANSWERS;
    }
}

void init_periodic_table() {
    int i;

    for (i = 0; i < NUM_ELEMENTS; i++) {
        periodic_table[i].name = malloc(50 * sizeof(char));
        periodic_table[i].symbol = malloc(3 * sizeof(char));
        periodic_table[i].atomic_number = i + 1;
    }
}

void print_question(struct question *question) {
    printf("%s\n", question->question);
}

int get_answer(struct question *question) {
    int answer;

    printf("Enter your answer (1-%d): ", NUM_ANSWERS - 1);
    scanf("%d", &answer);

    return answer;
}

void start_quiz() {
    int i, correct_answers = 0;

    srand(time(NULL));
    init_quiz_questions();
    init_periodic_table();

    for (i = 0; i < NUM_QUESTIONS; i++) {
        print_question(&quiz_questions[i]);
        if (get_answer(&quiz_questions[i]) == quiz_questions[i].answer) {
            correct_answers++;
        }
    }

    printf("You got %d out of %d questions correct.\n", correct_answers, NUM_QUESTIONS);
}

int main() {
    start_quiz();

    return 0;
}