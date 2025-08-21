//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_WORDS 10
#define WORD_LENGTH 10
#define MAX_ATTEMPTS 3

char words[NUM_WORDS][WORD_LENGTH] = {"apple", "banana", "cherry", "date", "elderberry", "fig", "grape", "honeydew", "kiwi", "lemon"};
int word_indices[NUM_WORDS];

void shuffle_words(void) {
    for (int i = 0; i < NUM_WORDS; i++) {
        int j = rand() % NUM_WORDS;
        char temp = words[i][0];
        words[i][0] = words[j][0];
        words[j][0] = temp;
        int k = rand() % WORD_LENGTH;
        while (k--) {
            temp = words[i][k + 1];
            words[i][k + 1] = words[j][k + 1];
            words[j][k + 1] = temp;
        }
        word_indices[i] = j;
    }
}

void print_word(int index) {
    for (int i = 0; i < WORD_LENGTH; i++) {
        printf("%c", words[index][i]);
    }
    printf(" ");
}

int main(void) {
    srand(time(NULL));
    shuffle_words();

    int score = 0;
    int attempts = 0;

    for (int i = 0; i < NUM_WORDS; i++) {
        int index = word_indices[i];
        printf("Word %d: ", i + 1);
        for (int j = 0; j < WORD_LENGTH; j++) {
            printf("_");
        }
        printf("\n");

        int correct = 0;
        while (attempts < MAX_ATTEMPTS) {
            char input[WORD_LENGTH];
            scanf("%s", input);

            for (int k = 0; k < WORD_LENGTH; k++) {
                if (input[k] == words[index][k]) {
                    correct++;
                }
            }

            if (correct == WORD_LENGTH) {
                break;
            }

            printf("Incorrect, try again.\n");
            attempts++;
        }

        if (correct == WORD_LENGTH) {
            score++;
        }
    }

    printf("Your final score is %d out of %d.\n", score, NUM_WORDS);

    return 0;
}