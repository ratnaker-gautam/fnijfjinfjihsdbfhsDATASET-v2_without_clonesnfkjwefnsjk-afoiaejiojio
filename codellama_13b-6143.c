//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: careful
/*
 * Word Frequency Counter
 *
 * This program reads a text file and counts the frequency of each word.
 * It ignores punctuation and only considers alphanumeric characters.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1024

int main(int argc, char *argv[]) {
    // Check command-line arguments
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open file and read contents
    FILE *file = fopen(argv[1], "r");
    if (!file) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    // Create a hash table to store word frequencies
    int hash_table[26];
    for (int i = 0; i < 26; i++) {
        hash_table[i] = 0;
    }

    // Read lines from file and update hash table
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)) {
        // Tokenize line and update hash table
        char *token = strtok(line, " ,.;:!?");
        while (token != NULL) {
            // Check if token is alphanumeric
            if (isalnum(token[0])) {
                // Get lowercase version of token
                char lowercase_token[MAX_WORD_LENGTH];
                strcpy(lowercase_token, token);
                for (int i = 0; i < strlen(token); i++) {
                    lowercase_token[i] = tolower(lowercase_token[i]);
                }

                // Update hash table
                int index = lowercase_token[0] - 'a';
                hash_table[index]++;
            }

            token = strtok(NULL, " ,.;:!?");
        }
    }

    // Print hash table
    for (int i = 0; i < 26; i++) {
        printf("%c: %d\n", 'a' + i, hash_table[i]);
    }

    // Close file
    fclose(file);

    return 0;
}