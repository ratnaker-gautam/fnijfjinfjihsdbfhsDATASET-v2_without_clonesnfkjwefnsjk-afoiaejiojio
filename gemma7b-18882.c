//Gemma-7B DATASET v1.0 Category: Spell checking ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 20

void spell_checker(char **words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        int word_length = strlen(words[i]);
        for (int j = 0; j < word_length; j++) {
            // Check if the letter is uppercase
            if (words[i][j] >= 'A' && words[i][j] <= 'Z') {
                // Convert the letter to lowercase
                words[i][j] = words[i][j] - 32;
            }
        }

        // Check if the word is in the dictionary
        int is_word_valid = 0;
        for (int k = 0; k < num_words; k++) {
            if (strcmp(words[i], words[k]) == 0) {
                is_word_valid = 1;
                break;
            }
        }

        // If the word is not valid, print an error
        if (!is_word_valid) {
            printf("Error: Word '%s' is not valid.\n", words[i]);
        }
    }
}

int main() {
    char **words = NULL;
    int num_words = 0;

    // Get the words from the user
    printf("Enter a list of words, separated by commas: ");
    char *line = NULL;
    getline(&line, NULL, stdin);

    // Split the line into words
    char *word = strtok(line, ",");
    while (word) {
        words = realloc(words, (num_words + 1) * sizeof(char *));
        words[num_words++] = strdup(word);
        word = strtok(NULL, ",");
    }

    // Spell check the words
    spell_checker(words, num_words);

    // Free the memory
    free(words);
    free(line);

    return 0;
}