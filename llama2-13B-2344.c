//LLAMA2-13B DATASET v1.0 Category: Game ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 100

int main() {
    int letters[MAX_LENGTH];
    int i, j, k;
    char word[MAX_LENGTH];
    char sentence[MAX_LENGTH * 5];
    int score = 0;

    srand(time(NULL));

    // Generate a random word
    for (i = 0; i < MAX_LENGTH; i++) {
        letters[i] = rand() % 26 + 'a';
    }

    // Print the word
    for (i = 0; i < MAX_LENGTH; i++) {
        printf("%c", letters[i]);
    }

    // Generate a random sentence
    for (i = 0; i < MAX_LENGTH * 5; i++) {
        sentence[i] = rand() % 26 + 'a';
    }

    // Print the sentence
    for (i = 0; i < MAX_LENGTH * 5; i++) {
        printf("%c", sentence[i]);
    }

    // Calculate the score
    for (i = 0; i < MAX_LENGTH; i++) {
        for (j = 0; j < MAX_LENGTH; j++) {
            if (letters[i] == sentence[j]) {
                score++;
            }
        }
    }

    // Print the score
    printf("Score: %d\n", score);

    return 0;
}