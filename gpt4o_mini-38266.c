//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024

// Function to check if a character is a word separator
int is_separator(char ch) {
    return ch == ' ' || ch == '\n' || ch == '\t' || ch == ',' || ch == '.' || ch == ';' || ch == '!' || ch == '?';
}

// Function to count the words in a given string
int count_words(const char *text) {
    int count = 0;
    int i = 0;
    int in_word = 0;

    while (text[i] != '\0') {
        // Check if the current character is a word separator
        if (is_separator(text[i])) {
            in_word = 0; // We are not in a word anymore
        } else {
            if (in_word == 0) {
                in_word = 1; // We found a start of a word
                count++;
            }
        }
        i++;
    }
    
    return count; // Return the total word count
}

// Main function
int main() {
    char buffer[MAX_BUFFER_SIZE];
    int total_words = 0;
    
    printf("Welcome to the C Word Count Tool!\n");
    printf("Please enter your text (CTRL+D to end input):\n");

    // Read standard input until EOF
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        total_words += count_words(buffer);
    }

    printf("Total word count: %d\n", total_words);
    return 0;
}