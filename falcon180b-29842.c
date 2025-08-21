//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 100
#define WORD_LENGTH 6

char words[MAX_WORDS][WORD_LENGTH + 1] = {"apple", "banana", "cherry", "date", "fig", "grape", "kiwi", "lemon", "mango", "orange", "pear", "plum", "quince", "raspberry", "strawberry", "tangerine", "watermelon", "xylophone", "yellow", "zebra"};

int main() {
    int num_words = sizeof(words) / sizeof(words[0]);
    int i, j, word_index, correct_words = 0, wrong_words = 0, total_words = 0;
    char user_input[WORD_LENGTH + 1];
    time_t start_time, end_time;
    double elapsed_time;

    srand(time(NULL));
    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be typing %d words.\n", num_words);
    printf("Press ENTER to begin...\n");
    scanf("%*c");

    start_time = time(NULL);
    for (i = 0; i < num_words; i++) {
        word_index = rand() % num_words;
        printf("%s\n", words[word_index]);
        fflush(stdout);
        total_words++;

        while (1) {
            if (fgets(user_input, sizeof(user_input), stdin) == NULL) {
                printf("Error: Failed to read input.\n");
                exit(EXIT_FAILURE);
            }

            if (user_input[0] == '\n') {
                user_input[0] = '\0';
            }

            if (strcmp(user_input, words[word_index]) == 0) {
                correct_words++;
                break;
            } else {
                wrong_words++;
            }
        }
    }

    end_time = time(NULL);
    elapsed_time = difftime(end_time, start_time);

    printf("\nTest complete!\n");
    printf("You typed %d words correctly and %d words incorrectly.\n", correct_words, wrong_words);
    printf("Your typing speed is %d words per minute.\n", (int)round((double)total_words / (elapsed_time / 60)));

    return 0;
}