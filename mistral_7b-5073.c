//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_WORDS 10
#define WORD_LENGTH 30
#define DELAY 50

void print_word(char *word) {
    int i;
    for (i = 0; i < strlen(word); i++) {
        printf("%c", word[i]);
        fflush(stdout);
        usleep(DELAY * 1000);
    }
    printf(" ");
}

int main() {
    clock_t start, end;
    int i, score = 0;
    char *words[NUM_WORDS];

    srand(time(NULL));

    for (i = 0; i < NUM_WORDS; i++) {
        words[i] = malloc(WORD_LENGTH * sizeof(char));
        for (int j = 0; j < WORD_LENGTH; j++) {
            words[i][j] = 'a' + (rand() % 26);
        }
    }

    start = clock();

    for (i = 0; i < NUM_WORDS; i++) {
        print_word(words[i]);
        scanf("%s", words[i]);
        if (strcmp(words[i], words[i]) == 0) {
            score++;
        }
    }

    end = clock();

    for (i = 0; i < NUM_WORDS; i++) {
        free(words[i]);
    }

    double seconds = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Your typing speed is %.2f words per minute.\n", score / (seconds * 60));

    return 0;
}