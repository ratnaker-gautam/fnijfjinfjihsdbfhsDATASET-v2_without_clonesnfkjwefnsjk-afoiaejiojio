//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// Define maximum size of input string
#define MAX_SIZE 1000

// Function to check if a character is a letter or digit
int is_valid_char(char c) {
    return (isalpha(c) || isdigit(c));
}

// Function to parse a string and count the number of words and sentences
void parse_string(char* str) {
    int word_count = 0;
    int sentence_count = 0;
    int in_word = 0;

    // Loop through each character in the string
    for (int i = 0; i < strlen(str); i++) {
        char c = tolower(str[i]);

        // Check if character is a letter or digit
        if (is_valid_char(c)) {
            in_word = 1;
        } else if (in_word) {
            in_word = 0;
            word_count++;
        }

        // Check for end of sentence
        if (c == '.' || c == '?' || c == '!') {
            sentence_count++;
        }
    }

    // Print results
    printf("Word count: %d\n", word_count);
    printf("Sentence count: %d\n", sentence_count);
}

int main() {
    // Prompt user for input
    printf("Enter a string to parse: ");
    char input_string[MAX_SIZE];
    fgets(input_string, MAX_SIZE, stdin);

    // Remove trailing newline character
    input_string[strcspn(input_string, "\n")] = '\0';

    // Parse input string
    parse_string(input_string);

    return 0;
}