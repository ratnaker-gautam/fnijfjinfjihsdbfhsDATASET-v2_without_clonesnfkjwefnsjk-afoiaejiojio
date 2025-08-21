//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Maximum word length
#define MAX_WORD_LEN 30

// Maximum number of words in the dictionary
#define MAX_WORDS 10000

// Dictionary of known words
char *dictionary[MAX_WORDS];

// Number of words in the dictionary
int num_words = 0;

// Function to load the dictionary from a file
void load_dictionary(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening dictionary file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_WORD_LEN + 1];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Remove newline character
        line[strcspn(line, "\n")] = 0;

        // Add word to dictionary
        dictionary[num_words++] = strdup(line);
    }

    fclose(fp);
}

// Function to check if a word is spelled correctly
bool is_spelled_correctly(char *word) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return true;
        }
    }

    return false;
}

// Function to print a list of suggested corrections for a misspelled word
void suggest_corrections(char *word) {
    // Create a list of suggested corrections
    char *corrections[MAX_WORDS];
    int num_corrections = 0;

    // Try all possible edits (insertions, deletions, substitutions, and transpositions)
    for (int i = 0; i < strlen(word); i++) {
        // Insertion
        for (char c = 'a'; c <= 'z'; c++) {
            char *new_word = malloc(strlen(word) + 2);
            strcpy(new_word, word);
            memmove(new_word + i + 1, new_word + i, strlen(word) - i);
            new_word[i] = c;
            if (is_spelled_correctly(new_word)) {
                corrections[num_corrections++] = new_word;
            }
            free(new_word);
        }

        // Deletion
        char *new_word = malloc(strlen(word));
        strcpy(new_word, word);
        memmove(new_word + i, new_word + i + 1, strlen(word) - i);
        if (is_spelled_correctly(new_word)) {
            corrections[num_corrections++] = new_word;
        }
        free(new_word);

        // Substitution
        for (char c = 'a'; c <= 'z'; c++) {
            char *new_word = malloc(strlen(word));
            strcpy(new_word, word);
            new_word[i] = c;
            if (is_spelled_correctly(new_word)) {
                corrections[num_corrections++] = new_word;
            }
            free(new_word);
        }

        // Transposition
        if (i > 0) {
            char *new_word = malloc(strlen(word));
            strcpy(new_word, word);
            char temp = new_word[i - 1];
            new_word[i - 1] = new_word[i];
            new_word[i] = temp;
            if (is_spelled_correctly(new_word)) {
                corrections[num_corrections++] = new_word;
            }
            free(new_word);
        }
    }

    // Print the list of suggested corrections
    if (num_corrections > 0) {
        printf("Suggested corrections:\n");
        for (int i = 0; i < num_corrections; i++) {
            printf("%s\n", corrections[i]);
            free(corrections[i]);
        }
    } else {
        printf("No suggested corrections found.\n");
    }
}

// Main function
int main(int argc, char *argv[]) {
    // Load the dictionary
    if (argc < 2) {
        printf("Usage: %s dictionary.txt\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    load_dictionary(argv[1]);

    // Get the word to check
    char word[MAX_WORD_LEN + 1];
    printf("Enter a word to check: ");
    scanf("%s", word);

    // Check if the word is spelled correctly
    if (is_spelled_correctly(word)) {
        printf("%s is spelled correctly.\n", word);
    } else {
        printf("%s is spelled incorrectly.\n", word);
        suggest_corrections(word);
    }

    return 0;
}