//GPT-4o-mini DATASET v1.0 Category: Game ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 5
#define MAX_LENGTH 100

typedef struct {
    char question[MAX_LENGTH];
    char options[4][MAX_LENGTH];
    char answer;
} TriviaQuestion;

void initialize_questions(TriviaQuestion *questions) {
    strcpy(questions[0].question, "What is the capital of France?");
    strcpy(questions[0].options[0], "A) Berlin");
    strcpy(questions[0].options[1], "B) Madrid");
    strcpy(questions[0].options[2], "C) Paris");
    strcpy(questions[0].options[3], "D) Rome");
    questions[0].answer = 'C';

    strcpy(questions[1].question, "Which planet is known as the Red Planet?");
    strcpy(questions[1].options[0], "A) Earth");
    strcpy(questions[1].options[1], "B) Mars");
    strcpy(questions[1].options[2], "C) Jupiter");
    strcpy(questions[1].options[3], "D) Venus");
    questions[1].answer = 'B';

    strcpy(questions[2].question, "Who wrote 'Romeo and Juliet'?");
    strcpy(questions[2].options[0], "A) Charles Dickens");
    strcpy(questions[2].options[1], "B) Mark Twain");
    strcpy(questions[2].options[2], "C) William Shakespeare");
    strcpy(questions[2].options[3], "D) Jane Austen");
    questions[2].answer = 'C';

    strcpy(questions[3].question, "What is the largest mammal in the world?");
    strcpy(questions[3].options[0], "A) Elephant");
    strcpy(questions[3].options[1], "B) Blue Whale");
    strcpy(questions[3].options[2], "C) Great White Shark");
    strcpy(questions[3].options[3], "D) Giraffe");
    questions[3].answer = 'B';

    strcpy(questions[4].question, "Which element has the chemical symbol 'O'?");
    strcpy(questions[4].options[0], "A) Gold");
    strcpy(questions[4].options[1], "B) Oxygen");
    strcpy(questions[4].options[2], "C) Silver");
    strcpy(questions[4].options[3], "D) Hydrogen");
    questions[4].answer = 'B';
}

void display_question(TriviaQuestion question) {
    printf("%s\n", question.question);
    for (int i = 0; i < 4; i++) {
        printf("%s\n", question.options[i]);
    }
}

int main() {
    TriviaQuestion questions[MAX_QUESTIONS];
    
    initialize_questions(questions);
    
    srand(time(NULL));
    int score = 0;

    for (int i = 0; i < MAX_QUESTIONS; i++) {
        int q_index = rand() % MAX_QUESTIONS;
        display_question(questions[q_index]);
        
        char user_answer;
        printf("Your answer (A/B/C/D): ");
        scanf(" %c", &user_answer);

        if (user_answer == questions[q_index].answer) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Wrong. The correct answer is %c.\n", questions[q_index].answer);
        }
        printf("\n");
    }

    printf("You scored %d out of %d.\n", score, MAX_QUESTIONS);
    
    return 0;
}