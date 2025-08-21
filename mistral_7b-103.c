//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_WORDS 10
#define WORD_LENGTH 30
#define NUM_ROUNDS 5

typedef struct {
    char word[WORD_LENGTH];
    int isTyped;
} Word;

Word words[MAX_WORDS];

void generateWords() {
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].isTyped = 0;
    }

    for (int i = 0; i < MAX_WORDS; i++) {
        int len = rand() % 10 + WORD_LENGTH;
        words[i].isTyped = 0;
        words[i].word[len] = '\0';
        for (int j = 0; j < len; j++) {
            words[i].word[j] = 'a' + rand() % 26;
        }
    }
}

int main() {
    srand(time(NULL));
    int score = 0;
    int round = 1;

    generateWords();

    while (round <= NUM_ROUNDS) {
        printf("Round %d:\n", round);
        for (int i = 0; i < MAX_WORDS; i++) {
            printf("%s ", words[i].word);
            fflush(stdout);
            usleep(100000);
        }
        printf("\n");

        for (int i = 0; i < MAX_WORDS; i++) {
            char input[WORD_LENGTH];
            printf("Enter word %d: ", i + 1);
            scanf("%s", input);

            if (strcmp(input, words[i].word) == 0) {
                words[i].isTyped = 1;
                score++;
            }
        }

        printf("Score: %d\n", score);
        round++;

        generateWords();
    }

    printf("Game Over. Final score: %d.\n", score);

    return 0;
}