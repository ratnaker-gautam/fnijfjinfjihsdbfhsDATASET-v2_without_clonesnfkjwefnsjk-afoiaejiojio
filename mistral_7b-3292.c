//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WORDS_COUNT 10
#define LINE_LENGTH 80
#define MAX_TRIES 5

typedef struct {
    char word[LINE_LENGTH];
    int len;
} Word;

void generateWords(Word* words) {
    for (int i = 0; i < WORDS_COUNT; i++) {
        snprintf(words[i].word, LINE_LENGTH, "%.*s%c", 15, "the quick brown fox jumps over the lazy dog", i % 2 ? ' ' : '\0');
        words[i].len = strlen(words[i].word);
    }
}

void printWord(const Word* word) {
    for (int i = 0; i < word->len; i++) {
        printf("%c", word->word[i]);
        fflush(stdout);
        usleep(50000);
    }
    printf(" ");
}

int main() {
    srand(time(NULL));

    Word words[WORDS_COUNT];
    generateWords(words);

    for (int i = 0; i < WORDS_COUNT; i++) {
        Word target;
        memcpy(&target, words + rand() % WORDS_COUNT, sizeof(Word));

        char userInput[LINE_LENGTH];
        int tries = 0;
        while (tries < MAX_TRIES) {
            printf("\nType the following word: ");
            fgets(userInput, sizeof(userInput), stdin);
            userInput[strcspn(userInput, "\n")] = '\0';

            if (strcmp(userInput, target.word) == 0) {
                printf("\nCorrect! Next word...\n");
                break;
            } else {
                printf("\nIncorrect. Try again.\n");
                tries++;
            }
        }

        if (tries == MAX_TRIES) {
            printf("\nGame Over. Better luck next time!\n");
            return 1;
        }

        for (int j = 0; j < target.len; j++) {
            printWord(&target);
        }
        printf("\n");
    }

    printf("\nCongratulations! You've passed the typing speed test.\n");

    return 0;
}