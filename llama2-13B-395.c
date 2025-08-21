//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: genius
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define WORD_SEPARATOR " \t\r\n"
#define MAX_WORD_LENGTH 20

// Structure to store word count data
typedef struct {
    int word_count;
    int longest_word_length;
} word_count_data;

// Function to count words in a given string
word_count_data count_words(char *string) {
    // Initialize word count and longest word length to 0
    word_count_data wc;
    wc.word_count = 0;
    wc.longest_word_length = 0;

    // Tokenize the input string using strtok()
    char *token = strtok(string, WORD_SEPARATOR);
    while (token != NULL) {
        // Check if the token is a word
        if (isalpha(token[0]) || token[0] == '_') {
            // Increment word count
            wc.word_count++;

            // Check if the current word is longer than the longest word
            if (strlen(token) > wc.longest_word_length) {
                wc.longest_word_length = strlen(token);
            }
        }

        // Get the next token
        token = strtok(NULL, WORD_SEPARATOR);
    }

    return wc;
}

int main() {
    // Get the input string from the user
    char input_string[100];
    printf("Enter a string: ");
    fgets(input_string, 100, stdin);

    // Count the words in the input string
    word_count_data wc = count_words(input_string);

    // Print the word count and longest word length
    printf("Word count: %d\nLongest word length: %d\n", wc.word_count, wc.longest_word_length);

    return 0;
}