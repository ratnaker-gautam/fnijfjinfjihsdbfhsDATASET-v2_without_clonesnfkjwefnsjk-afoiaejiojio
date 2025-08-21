//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 5
#define MAX_OPTIONS 4

typedef struct {
    char element[20];
    char symbol[5];
    char options[MAX_OPTIONS][20];
    int correct_answer_index;
} Question;

void initialize_questions(Question *questions) {
    strcpy(questions[0].element, "Hydrogen");
    strcpy(questions[0].symbol, "H");
    strcpy(questions[0].options[0], "H");
    strcpy(questions[0].options[1], "He");
    strcpy(questions[0].options[2], "O");
    strcpy(questions[0].options[3], "Li");
    questions[0].correct_answer_index = 0;

    strcpy(questions[1].element, "Carbon");
    strcpy(questions[1].symbol, "C");
    strcpy(questions[1].options[0], "C");
    strcpy(questions[1].options[1], "N");
    strcpy(questions[1].options[2], "O");
    strcpy(questions[1].options[3], "Ar");
    questions[1].correct_answer_index = 0;

    strcpy(questions[2].element, "Oxygen");
    strcpy(questions[2].symbol, "O");
    strcpy(questions[2].options[0], "O");
    strcpy(questions[2].options[1], "N");
    strcpy(questions[2].options[2], "F");
    strcpy(questions[2].options[3], "He");
    questions[2].correct_answer_index = 0;

    strcpy(questions[3].element, "Iron");
    strcpy(questions[3].symbol, "Fe");
    strcpy(questions[3].options[0], "Fe");
    strcpy(questions[3].options[1], "Au");
    strcpy(questions[3].options[2], "Ag");
    strcpy(questions[3].options[3], "Cu");
    questions[3].correct_answer_index = 0;

    strcpy(questions[4].element, "Neon");
    strcpy(questions[4].symbol, "Ne");
    strcpy(questions[4].options[0], "Ne");
    strcpy(questions[4].options[1], "Ar");
    strcpy(questions[4].options[2], "Kr");
    strcpy(questions[4].options[3], "Xe");
    questions[4].correct_answer_index = 0;
}

void shuffle_questions(Question *questions, int size) {
    srand(time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Question temp = questions[i];
        questions[i] = questions[j];
        questions[j] = temp;
    }
}

void display_question(Question *q) {
    printf("Question: What is the symbol for %s?\n", q->element);
    for (int i = 0; i < MAX_OPTIONS; i++) {
        printf("%d. %s\n", i + 1, q->options[i]);
    }
}

int get_user_answer() {
    int user_answer;
    printf("Enter your answer (1-%d): ", MAX_OPTIONS);
    scanf("%d", &user_answer);
    return user_answer - 1; // Return index
}

void display_result(int score) {
    printf("\nYou scored %d out of %d!\n", score, MAX_QUESTIONS);
    printf("Thanks for playing!\n");
}

int main() {
    Question questions[MAX_QUESTIONS];
    int score = 0;

    printf("Welcome to the Periodic Table Quiz!\n");
    printf("You will be asked %d questions. Choose the correct symbol for each element.\n", MAX_QUESTIONS);
    
    initialize_questions(questions);
    shuffle_questions(questions, MAX_QUESTIONS);

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        display_question(&questions[i]);
        int user_answer = get_user_answer();
        
        if (user_answer == questions[i].correct_answer_index) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong! The correct answer was %s.\n", questions[i].symbol);
        }
    }

    display_result(score);
    return 0;
}