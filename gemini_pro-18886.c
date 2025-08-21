//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_LEN 100

// Load dictionary into memory
char *dictionary[MAX_WORDS];
int num_words = 0;

int load_dictionary(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return -1;
    }

    char line[MAX_LEN];
    while (fgets(line, MAX_LEN, fp) != NULL) {
        // Remove newline character
        line[strcspn(line, "\n")] = '\0';

        // Convert to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Add word to dictionary
        dictionary[num_words++] = strdup(line);
    }

    fclose(fp);

    return 0;
}

// Check if word is in dictionary
int is_in_dictionary(char *word) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

// Spell check a sentence
void spell_check(char *sentence) {
    // Tokenize sentence into words
    char *words[MAX_WORDS];
    int num_words = 0;

    char *token = strtok(sentence, " ");
    while (token != NULL) {
        words[num_words++] = token;
        token = strtok(NULL, " ");
    }

    // Check each word for spelling errors
    for (int i = 0; i < num_words; i++) {
        if (!is_in_dictionary(words[i])) {
            printf("Misspelled word: %s\n", words[i]);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <dictionary file> <sentence to spell check>\n", argv[0]);
        return 1;
    }

    // Load dictionary
    if (load_dictionary(argv[1]) != 0) {
        printf("Error loading dictionary\n");
        return 1;
    }

    // Spell check sentence
    spell_check(argv[2]);

    return 0;
}