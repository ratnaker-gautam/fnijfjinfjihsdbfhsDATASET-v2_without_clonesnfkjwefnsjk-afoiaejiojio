//Gemma-7B DATASET v1.0 Category: Online Examination System ; Style: creative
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
    {"What is the meaning of the word 'entrepreneur'?", {"a. A person who starts and manages their own business", "b. A person who is good at math", "c. A person who is good at writing", "d. A person who is good at science"}, 1},
    {"Which planet is the largest in the solar system?", {"a. Mars", "b. Earth", "c. Jupiter", "d. Saturn"}, 2},
    {"Which scientist invented the theory of relativity?", {"a. Albert Einstein", "b. Isaac Newton", "c. Charles Darwin", "d. Galileo Galilei"}, 3},
    {"What is the capital of France?", {"a. Paris", "b. Lyon", "c. Marseille", "d. Bordeaux"}, 4},
    {"Which animal is known for its intelligence?", {"a. Dog", "b. Cat", "c. Horse", "d. Elephant"}, 5},
    {"Which fruit is the most popular in the world?", {"a. Apple", "b. Orange", "c. Banana", "d. Mango"}, 6},
    {"Which composer wrote the symphony 'Moonlight Sonata'?", {"a. Ludwig van Beethoven", "b. Franz Schubert", "c. Wolfgang Amadeus Mozart", "d. Gioachino Rossini"}, 7},
    {"What is the meaning of the word 'entrepreneur' in French?", {"a. Une personne qui démarque et gère sa propre entreprise", "b. Une personne qui est bonne en math", "c. Une personne qui est bonne en écriving", "d. Une personne qui est bonne en science"}, 8},
    {"Which city is known for its skyscrapers?", {"a. New York", "b. Los Angeles", "c. Chicago", "d. Hong Kong"}, 9},
    {"What is the meaning of the word 'entrepreneur' in Spanish?", {"a. Una persona que comienza y gestiona su propia empresa", "b. Una persona que es buena en matemáticas", "c. Una persona que es buena en escritura", "d. Una persona que es buena en ciencia"}, 10}
};

int main() {
    int i, score = 0, currentQuestion = 0;

    system("cls");

    printf("Welcome to the C Online Examination System!\n");
    printf("---------------------------------------\n");

    for (i = 0; i < MAX_QUESTIONS; i++) {
        printf("Question %d: %s\n", i + 1, questions[i].question);

        for (int j = 0; j < MAX_ANSWERS; j++) {
            printf("Answer %d: %s\n", j + 1, questions[i].answers[j]);
        }

        printf("Please select your answer: ");
        int answer = getchar();

        if (answer == questions[i].correctAnswer) {
            score++;
        }

        currentQuestion++;
    }

    printf("Your total score is: %d/10\n", score);

    return 0;
}