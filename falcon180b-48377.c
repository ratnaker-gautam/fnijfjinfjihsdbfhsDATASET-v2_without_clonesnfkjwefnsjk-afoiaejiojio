//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 10

struct word {
    char word[MAX_WORD_LENGTH];
    int length;
};

void generate_random_word(struct word *word) {
    char letters[] = "abcdefghijklmnopqrstuvwxyz";
    int i, j;

    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        word->word[i] = letters[rand() % 26];
    }

    word->length = rand() % (MAX_WORD_LENGTH - 3) + 3;
}

int main() {
    struct word words[MAX_WORDS];
    int num_words, i, j;
    char input_buffer[MAX_WORD_LENGTH];
    int correct_words = 0, incorrect_words = 0, total_words = 0;
    int start_time, end_time, elapsed_time;

    srand(time(NULL));

    for (i = 0; i < MAX_WORDS; i++) {
        generate_random_word(&words[i]);
    }

    num_words = rand() % MAX_WORDS;

    printf("You will be typing %d random words.\n", num_words);

    for (i = 0; i < num_words; i++) {
        printf("Word %d: %s\n", i + 1, words[i].word);
    }

    start_time = clock();

    for (i = 0; i < num_words; i++) {
        printf("Type word %d: ", i + 1);
        fgets(input_buffer, MAX_WORD_LENGTH, stdin);
        input_buffer[strcspn(input_buffer, "\n")] = '\0';

        if (strcmp(input_buffer, words[i].word) == 0) {
            correct_words++;
        } else {
            incorrect_words++;
        }

        total_words++;
    }

    end_time = clock();
    elapsed_time = (end_time - start_time) / (double) CLOCKS_PER_SEC;

    printf("\nYou typed %d correct words and %d incorrect words out of %d total words.\n",
           correct_words, incorrect_words, total_words);

    if (elapsed_time > 0) {
        printf("Your typing speed is %.2f words per second.\n", (double) total_words / elapsed_time);
    } else {
        printf("The test took less than one second.\n");
    }

    return 0;
}