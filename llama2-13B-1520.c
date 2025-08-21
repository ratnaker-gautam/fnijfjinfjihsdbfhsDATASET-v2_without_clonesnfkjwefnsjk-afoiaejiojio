//LLAMA2-13B DATASET v1.0 Category: Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1024
#define CHAR_COUNT 26

int main() {
    char *words[CHAR_COUNT];
    int i, j, k;
    clock_t start, end;

    // Generate 26 random words
    for (i = 0; i < CHAR_COUNT; i++) {
        words[i] = malloc(MAX_LENGTH * sizeof(char));
        for (j = 0; j < MAX_LENGTH; j++) {
            words[i][j] = 'a' + (rand() % 26);
        }
    }

    // Shuffle the words
    for (i = 0; i < CHAR_COUNT; i++) {
        for (j = 0; j < CHAR_COUNT; j++) {
            k = rand() % (i + 1);
            swap(words[i], words[k]);
        }
    }

    // Print the shuffled words
    for (i = 0; i < CHAR_COUNT; i++) {
        printf("%s\n", words[i]);
    }

    // Measure the execution time
    start = clock();
    for (i = 0; i < CHAR_COUNT; i++) {
        for (j = 0; j < CHAR_COUNT; j++) {
            swap(words[i], words[j]);
        }
    }
    end = clock();
    printf("Execution time: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}

void swap(char *word1, char *word2) {
    char temp = word1[0];
    word1[0] = word2[0];
    word2[0] = temp;
}