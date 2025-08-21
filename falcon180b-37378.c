//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define WORD_LENGTH_MIN 5
#define WORD_LENGTH_MAX 15

int main() {
    srand(time(NULL));
    char words[MAX_WORDS][WORD_LENGTH_MAX];
    int num_words = rand() % (MAX_WORDS - 5) + 5;
    int i, j;

    for (i = 0; i < num_words; i++) {
        j = rand() % (WORD_LENGTH_MAX - WORD_LENGTH_MIN) + WORD_LENGTH_MIN;
        words[i][0] = (char) (rand() % 26 + 'a');
        for (int k = 1; k < j; k++) {
            words[i][k] = (char) (rand() % 26 + 'a');
        }
        words[i][j] = '\0';
    }

    int correct_words = 0;
    int wrong_words = 0;
    int num_chars = 0;
    int num_correct_chars = 0;

    printf("Welcome to the typing speed test!\n");
    printf("You will be typing %d words.\n", num_words);

    for (i = 0; i < num_words; i++) {
        printf("Word %d: %s\n", i + 1, words[i]);
        fflush(stdout);

        char input[WORD_LENGTH_MAX];
        fgets(input, WORD_LENGTH_MAX, stdin);

        if (strcmp(input, words[i]) == 0) {
            correct_words++;
            num_correct_chars += strlen(input);
        } else {
            wrong_words++;
        }

        num_chars += strlen(input);
    }

    float speed = (float) num_correct_chars / (5.0 * num_words);
    float accuracy = (float) correct_words / num_words;

    printf("You typed %d words, with %d correct and %d wrong.\n", num_words, correct_words, wrong_words);
    printf("Your typing speed is %.2f words per minute, with an accuracy of %.2f%%.\n", speed, accuracy * 100.0);

    return 0;
}