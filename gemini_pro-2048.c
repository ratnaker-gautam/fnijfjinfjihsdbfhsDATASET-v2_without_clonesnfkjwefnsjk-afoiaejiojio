//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WORDS_COUNT 100
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN + 1];
    int len;
} Word;

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create an array of words
    Word words[WORDS_COUNT];
    for (int i = 0; i < WORDS_COUNT; i++) {
        // Generate a random word length
        int len = rand() % MAX_WORD_LEN + 1;

        // Generate a random word
        for (int j = 0; j < len; j++) {
            words[i].word[j] = 'a' + rand() % 26;
        }

        // Terminate the string
        words[i].word[len] = '\0';

        // Store the word length
        words[i].len = len;
    }

    // Print the words to the console
    for (int i = 0; i < WORDS_COUNT; i++) {
        printf("%s ", words[i].word);
    }

    // Get the user input
    char input[MAX_WORD_LEN + 1];
    scanf("%s", input);

    // Calculate the typing speed
    int typed_words = 0;
    int typed_chars = 0;
    for (int i = 0; i < WORDS_COUNT; i++) {
        if (strcmp(input, words[i].word) == 0) {
            typed_words++;
            typed_chars += words[i].len;
        }
    }

    // Print the typing speed
    printf("Your typing speed is %d words per minute or %d characters per minute.\n", typed_words * 60 / 10, typed_chars * 60 / 10);

    return 0;
}