//Falcon-180B DATASET v1.0 Category: Memory management ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100

typedef struct word_t {
    char *word;
    int count;
} Word;

int main() {
    char input[1000];
    char *word;
    Word words[MAX_WORDS];
    int num_words = 0;
    int i;

    // Initialize all word counts to 0
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].word = NULL;
        words[i].count = 0;
    }

    // Read input from user
    printf("Enter some text: ");
    fgets(input, sizeof(input), stdin);

    // Tokenize input into words
    word = strtok(input, " \t\n\r\f\v");
    while (word!= NULL) {
        // Check if we have reached the maximum number of words
        if (num_words >= MAX_WORDS) {
            printf("Error: Too many words.\n");
            return 1;
        }

        // Check if the word already exists
        i = 0;
        while (i < num_words && strcmp(words[i].word, word)!= 0) {
            i++;
        }

        // Word already exists, increment count
        if (i < num_words) {
            words[i].count++;
        } else {
            // Word does not exist, add it to the array
            words[num_words].word = strdup(word);
            words[num_words].count = 1;
            num_words++;
        }

        // Get the next word
        word = strtok(NULL, " \t\n\r\f\v");
    }

    // Print the word counts
    printf("Word counts:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Free memory
    for (i = 0; i < num_words; i++) {
        free(words[i].word);
    }

    return 0;
}