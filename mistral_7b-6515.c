//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 50
#define WORD_LENGTH 40
#define NUM_ROUNDS 3
#define BUFFER_SIZE 1024

void print_words(char words[][WORD_LENGTH], int count) {
    int i;
    for (i = 0; i < count; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
}

void generate_words(char words[][WORD_LENGTH], int count) {
    int i, len;
    for (i = 0; i < count; i++) {
        words[i][0] = '!';
        len = WORD_LENGTH - 1;
        for (; len > 0; len--) {
            words[i][len] = (char) (rand() % 26 + 'a');
        }
        words[i][len] = '\0';
    }
}

int main() {
    char words[MAX_WORDS][WORD_LENGTH];
    int round, i, j, score = 0;

    srand(time(NULL));

    printf("Welcome to the Surprised C Typing Speed Test!\n");
    printf("Prepare yourself for a typing adventure!\n");

    generate_words(words, MAX_WORDS);
    print_words(words, MAX_WORDS);

    for (round = 0; round < NUM_ROUNDS; round++) {
        printf("\nRound %d:\n", round + 1);
        for (i = 0; i < MAX_WORDS; i++) {
            printf("%s | ", words[i]);
            fflush(stdout);

            char input[BUFFER_SIZE];
            fgets(input, BUFFER_SIZE, stdin);

            for (j = 0; j < WORD_LENGTH && input[j] != '\n'; j++) {
                if (input[j] != words[i][j]) {
                    printf("Error: expected '%c' but got '%c'\n", words[i][j], input[j]);
                    break;
                }
            }

            if (j == WORD_LENGTH) {
                printf("Correct!\n");
                score++;
            }
        }
        printf("Round %d score: %d\n", round + 1, score);
    }

    printf("\nCongratulations, you have completed the Surprised C Typing Speed Test!\n");
    printf("Your total score is: %d\n", score);

    return 0;
}