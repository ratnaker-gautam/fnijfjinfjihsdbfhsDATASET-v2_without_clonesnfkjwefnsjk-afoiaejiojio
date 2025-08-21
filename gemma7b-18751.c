//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUESTIONS 10
#define MAX_ANSWERS 4

typedef struct Question {
    char question[256];
    char answers[MAX_ANSWERS][256];
    int correctAnswer;
} Question;

Question questions[MAX_QUESTIONS] = {
    {"What is the meaning of the word 'entrepreneur'?", {"a. A person who starts and manages their own business", "b. A person who works for a corporation", "c. A person who is wealthy", "d. A person who is skilled in marketing"}, 1},
    {"Which scientist invented the theory of relativity?", {"a. Albert Einstein", "b. Isaac Newton", "c. Charles Darwin", "d. William Heisenberg"}, 2},
    {"What is the capital of France?", {"a. Paris", "b. Lyon", "c. Marseille", "d. Bordeaux"}, 3},
    {"Which planet is the largest?", {"a. Earth", "b. Mars", "c. Jupiter", "d. Saturn"}, 4},
    {"What is the sound of one hand clapping?", {"a. Silence", "b. A hum", "c. A click", "d. A thud"}, 5},
    {"Which animal is known for its sharp eyesight?", {"a. Owl", "b. Tiger", "c. Hawk", "d. Lion"}, 6},
    {"What is the meaning of the word 'entrepreneur' in French?", {"a. Une personne qui démarque et gère sa propre entreprise", "b. Une personne qui travaille pour une corporation", "c. Une personne qui est riche", "d. Une personne qui est Skilled en marketing"}, 1},
    {"Which scientist invented the theory of relativity in French?", {"a. Albert Einstein", "b. Isaac Newton", "c. Charles Darwin", "d. William Heisenberg"}, 2},
    {"What is the capital of France in French?", {"a. Paris", "b. Lyon", "c. Marseille", "d. Bordeaux"}, 3},
    {"Which planet is the largest in French?", {"a. Terre", "b. Mars", "c. Jupiter", "d. Saturne"}, 4},
    {"What is the sound of one hand clapping in French?", {"a. Silence", "b. Un son", "c. Un clic", "d. Un thud"}, 5}
};

int main() {
    int i, score = 0, totalQuestions = 0;

    for (i = 0; i < MAX_QUESTIONS; i++) {
        totalQuestions++;
    }

    printf("Total number of questions: %d\n", totalQuestions);

    for (i = 0; i < MAX_QUESTIONS; i++) {
        printf("%s\n", questions[i].question);

        for (int j = 0; j < MAX_ANSWERS; j++) {
            printf("  %s\n", questions[i].answers[j]);
        }

        printf("Enter your answer: ");
        char answer[256];
        scanf("%s", answer);

        if (strcmp(answer, questions[i].answers[questions[i].correctAnswer]) == 0) {
            score++;
        }
    }

    printf("Your score: %d/%d\n", score, totalQuestions);

    return 0;
}