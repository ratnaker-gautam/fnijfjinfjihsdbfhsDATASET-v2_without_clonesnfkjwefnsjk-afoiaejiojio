//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32

// Function to count the number of words in a line
int count_words(char *line) {
    int word_count = 0;
    char *token;

    while ((token = strtok(line, " \t")) != NULL) {
        word_count++;
    }

    return word_count;
}

// Function to count the number of vowels in a word
int count_vowels(char *word) {
    int vowel_count = 0;
    char c;

    for (int i = 0; i < strlen(word); i++) {
        c = word[i];

        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
            vowel_count++;
        }
    }

    return vowel_count;
}

int main() {
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    int vowel_count = 0;

    // Read input from standard input
    while (fgets(line, MAX_LINE_LENGTH, stdin) != NULL) {
        // Tokenize the line into words
        char *token = strtok(line, " \t");

        while (token != NULL) {
            // Count the number of words in the line
            word_count++;

            // Count the number of vowels in each word
            vowel_count += count_vowels(token);

            // Advance to the next word
            token = strtok(NULL, " \t");
        }
    }

    // Print the results
    printf("Number of words: %d\n", word_count);
    printf("Total number of vowels: %d\n", vowel_count);

    return 0;
}