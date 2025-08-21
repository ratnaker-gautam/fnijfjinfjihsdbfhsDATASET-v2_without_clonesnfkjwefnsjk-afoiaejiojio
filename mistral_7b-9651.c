//MISTRAL-7B DATASET v1.0 Category: Data structures visualization ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ANSWERS_COUNT 9
#define ANSWER_LENGTH 20

typedef struct MagicBall {
    char answers[ANSWERS_COUNT][ANSWER_LENGTH];
    int index;
} MagicBall;

void loadAnswers(MagicBall *ball) {
    char filename[30] = "answers.txt";
    FILE *file = fopen(filename, "r");

    if (file) {
        for (int i = 0; i < ANSWERS_COUNT; i++) {
            fgets(ball->answers[i], ANSWER_LENGTH, file);
            ball->answers[i][strlen(ball->answers[i]) - 1] = '\0'; // Remove newline character
        }

        fclose(file);
    } else {
        printf("Error: Unable to open file %s\n", filename);
        exit(1);
    }
}

void printAnswer(MagicBall *ball) {
    printf("\n");
    printf("---------------------------------\n");
    printf("| %s |\n", ball->answers[ball->index]);
    printf("---------------------------------\n");
}

void rollDice(MagicBall *ball) {
    ball->index = (ball->index + 1) % ANSWERS_COUNT;
}

int main() {
    srand(time(NULL));

    MagicBall ball;
    loadAnswers(&ball);

    printf("Welcome to the Magic 8 Ball!\n");
    printf("Ask me a question and I will give you an answer.\n");

    for (int i = 0; i < 5; i++) {
        rollDice(&ball);
        printAnswer(&ball);
    }

    return 0;
}

// answers.txt content:
// It is certain
// It is decidedly so
// Without a doubt
// Yes, definitely
// You may rely on it
// As I see it, yes
// Most likely
// Outlook good
// Signs point to yes
// Yes
// No
// Don't bet on it
// My reply is no
// My sources say no
// Outlook not so good
// Signs point to no
// No, I don't think so
// Concentrate and ask again
// Ask again later
// Better not tell you now