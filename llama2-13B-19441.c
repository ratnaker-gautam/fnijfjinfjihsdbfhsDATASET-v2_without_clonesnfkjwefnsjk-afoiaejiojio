//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LENGTH 20
#define MIN_WORD_LENGTH 3

// Declare a list of words
typedef struct word {
    char *text;
    size_t length;
} Word;

// Declare an array of words
Word words[10];

int main() {
    // Initialize the array of words
    for (int i = 0; i < 10; i++) {
        words[i].text = malloc(MAX_WORD_LENGTH * sizeof(char));
        words[i].length = 0;
    }

    // Ask the user for a list of words
    printf("Enter a list of words, separated by a space:\n");
    char input[100];
    fgets(input, 100, stdin);

    // Tokenize the input string
    char *token = strtok(input, " ");
    int i = 0;
    while (token != NULL) {
        // Check if the token is a word
        if (isalpha(token[0])) {
            // Add the word to the list
            words[i].text = token;
            words[i].length = strlen(token);
            i++;
        }
        token = strtok(NULL, " ");
    }

    // Print the list of words
    for (int i = 0; i < 10; i++) {
        printf("%d: %s (%lu bytes)\n", i, words[i].text, words[i].length);
    }

    // Free the memory allocated for the words
    for (int i = 0; i < 10; i++) {
        free(words[i].text);
    }

    return 0;
}