//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CHAR_COUNT 26
#define WORD_COUNT 5
#define WORD_LENGTH 10

char words[WORD_COUNT][WORD_LENGTH] = {
    "programming",
    "is",
    "fun",
    "and",
    "easy"
};

int main() {
    int i, j, correct = 0, incorrect = 0, total = 0;
    int char_index = 0;
    char input[1000];
    char correct_word[WORD_LENGTH];
    time_t start_time, end_time;

    srand(time(NULL));
    for (i = 0; i < WORD_COUNT; i++) {
        for (j = 0; j < WORD_LENGTH; j++) {
            correct_word[j] = words[i][j];
        }
    }

    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be typing %d words with a total of %d characters.\n", WORD_COUNT, CHAR_COUNT);
    printf("Press enter to begin...\n");
    fgets(input, sizeof(input), stdin);

    start_time = time(NULL);

    while (1) {
        int word_index = rand() % WORD_COUNT;
        char *word = words[word_index];
        int word_length = strlen(word);
        int k = 0;
        for (j = 0; j < word_length; j++) {
            input[k++] = word[j];
        }
        input[k] = '\0';

        printf("\nType the following word: %s\n", input);

        fgets(input, sizeof(input), stdin);

        for (j = 0; j < strlen(input); j++) {
            if (j < strlen(word)) {
                if (input[j] == word[j]) {
                    correct++;
                } else {
                    incorrect++;
                }
            } else {
                incorrect++;
            }
        }

        total++;

        if (total == CHAR_COUNT) {
            break;
        }
    }

    end_time = time(NULL);

    printf("\nYou've finished typing %d words with %d correct and %d incorrect characters.\n", WORD_COUNT, correct, incorrect);
    printf("Your typing speed is %d characters per second.\n", (CHAR_COUNT - incorrect) / (end_time - start_time));

    return 0;
}