//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_SIZE 100
#define MAX_DICTIONARY_SIZE 10000

// Dictionary
char* dictionary[MAX_DICTIONARY_SIZE];
int dictionary_size = 0;

// Load dictionary from file
void load_dictionary(const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening dictionary file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_WORD_SIZE];
    while (fgets(line, MAX_WORD_SIZE, fp) != NULL) {
        // Remove newline character
        line[strcspn(line, "\n")] = 0;

        // Convert to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Add word to dictionary
        dictionary[dictionary_size++] = strdup(line);
    }

    fclose(fp);
}

// Check if word is in dictionary
int is_in_dictionary(const char* word) {
    for (int i = 0; i < dictionary_size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

// Suggest corrections for misspelled word
char** suggest_corrections(const char* word, int* num_suggestions) {
    // Initialize suggestions array
    char** suggestions = malloc(MAX_WORD_SIZE * sizeof(char*));
    *num_suggestions = 0;

    // Check for common misspellings
    if (strlen(word) > 2) {
        // Transpose adjacent characters
        for (int i = 0; i < strlen(word) - 1; i++) {
            char* transposed = malloc(MAX_WORD_SIZE * sizeof(char));
            strncpy(transposed, word, i);
            transposed[i] = word[i + 1];
            transposed[i + 1] = word[i];
            strncpy(transposed + i + 2, word + i + 2, strlen(word) - i - 2);
            if (is_in_dictionary(transposed)) {
                suggestions[*num_suggestions] = transposed;
                (*num_suggestions)++;
            } else {
                free(transposed);
            }
        }

        // Replace single character with another
        for (int i = 0; i < strlen(word); i++) {
            for (char c = 'a'; c <= 'z'; c++) {
                if (c != word[i]) {
                    char* replaced = malloc(MAX_WORD_SIZE * sizeof(char));
                    strncpy(replaced, word, i);
                    replaced[i] = c;
                    strncpy(replaced + i + 1, word + i + 1, strlen(word) - i - 1);
                    if (is_in_dictionary(replaced)) {
                        suggestions[*num_suggestions] = replaced;
                        (*num_suggestions)++;
                    } else {
                        free(replaced);
                    }
                }
            }
        }

        // Remove single character
        for (int i = 0; i < strlen(word); i++) {
            char* removed = malloc(MAX_WORD_SIZE * sizeof(char));
            strncpy(removed, word, i);
            strncpy(removed + i, word + i + 1, strlen(word) - i - 1);
            if (is_in_dictionary(removed)) {
                suggestions[*num_suggestions] = removed;
                (*num_suggestions)++;
            } else {
                free(removed);
            }
        }

        // Add single character
        for (int i = 0; i <= strlen(word); i++) {
            for (char c = 'a'; c <= 'z'; c++) {
                char* added = malloc(MAX_WORD_SIZE * sizeof(char));
                strncpy(added, word, i);
                added[i] = c;
                strncpy(added + i + 1, word + i, strlen(word) - i);
                if (is_in_dictionary(added)) {
                    suggestions[*num_suggestions] = added;
                    (*num_suggestions)++;
                } else {
                    free(added);
                }
            }
        }
    }

    return suggestions;
}

// Print spell check report
void spell_check(const char* text) {
    // Split text into words
    char* words[MAX_WORD_SIZE];
    int num_words = 0;
    char* word = strtok(text, " ");
    while (word != NULL) {
        words[num_words++] = word;
        word = strtok(NULL, " ");
    }

    // Check each word for spelling errors
    for (int i = 0; i < num_words; i++) {
        // Convert word to lowercase
        for (int j = 0; j < strlen(words[i]); j++) {
            words[i][j] = tolower(words[i][j]);
        }

        // If word is not in dictionary, print suggestions
        if (!is_in_dictionary(words[i])) {
            int num_suggestions;
            char** suggestions = suggest_corrections(words[i], &num_suggestions);

            printf("'%s' is misspelled.\n", words[i]);
            if (num_suggestions == 0) {
                printf("No suggestions found.\n");
            } else {
                printf("Suggestions:\n");
                for (int j = 0; j < num_suggestions; j++) {
                    printf(" - %s\n", suggestions[j]);
                }
            }

            // Free suggestions
            for (int j = 0; j < num_suggestions; j++) {
                free(suggestions[j]);
            }
            free(suggestions);
        }
    }
}

int main() {
    // Load dictionary
    load_dictionary("english_dictionary.txt");

    // Get text from user
    char text[1000];
    printf("Enter text to spell check: ");
    fgets(text, 1000, stdin);

    // Spell check text
    spell_check(text);

    return 0;
}