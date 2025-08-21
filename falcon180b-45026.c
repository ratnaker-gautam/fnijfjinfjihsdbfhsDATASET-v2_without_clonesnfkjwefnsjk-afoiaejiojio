//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 30

struct word {
    char word[MAX_WORD_LENGTH];
    int length;
};

struct word words[MAX_WORDS];

void generate_random_word(struct word *word) {
    char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int word_length = rand() % 10 + 1;
    int i;

    for (i = 0; i < word_length; i++) {
        word->word[i] = charset[rand() % strlen(charset)];
    }

    word->length = word_length;
}

void generate_words() {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        generate_random_word(&words[i]);
    }
}

int main() {
    srand(time(NULL));
    generate_words();

    int total_chars = 0;
    int correct_chars = 0;
    int wrong_chars = 0;
    int num_words = 0;

    printf("Welcome to the typing speed test!\n");
    printf("You will be typing %d random words.\n", MAX_WORDS);
    printf("Press enter to begin.\n");

    getchar();

    clock_t start_time = clock();

    while (num_words < MAX_WORDS) {
        int word_index = rand() % MAX_WORDS;
        struct word *word = &words[word_index];

        char input[MAX_WORD_LENGTH];
        int input_length = 0;

        printf("Word %d: ", num_words + 1);
        fflush(stdout);

        while (input_length < word->length && input[input_length]!= '\n') {
            input[input_length] = getchar();
            input_length++;
        }

        input[input_length] = '\0';

        if (strcmp(input, word->word) == 0) {
            correct_chars += word->length;
        } else {
            wrong_chars += word->length;
        }

        total_chars += word->length;
        num_words++;
    }

    clock_t end_time = clock();
    double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf("\nYou have typed %d characters, including %d correct and %d incorrect characters.\n", total_chars, correct_chars, wrong_chars);
    printf("Your typing speed is %d characters per second.\n", (int)((double)total_chars / elapsed_time));

    return 0;
}