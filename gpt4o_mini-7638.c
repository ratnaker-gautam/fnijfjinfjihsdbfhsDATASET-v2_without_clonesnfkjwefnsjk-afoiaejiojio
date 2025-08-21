//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 1000
#define MAX_INPUT_LENGTH 500

// Structure for storing dictionary words
typedef struct {
    char words[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int count;
} Dictionary;

void loadDictionary(Dictionary *dict, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Oh no! Can't open dictionary file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    dict->count = 0;
    while (fgets(dict->words[dict->count], MAX_WORD_LENGTH, file) != NULL && dict->count < DICTIONARY_SIZE) {
        // Remove newline character from the word
        dict->words[dict->count][strcspn(dict->words[dict->count], "\n")] = 0;
        dict->count++;
    }
    fclose(file);

    printf("Phew! Loaded %d words from the dictionary.\n", dict->count);
}

int isWordInDictionary(const Dictionary *dict, const char *word) {
    for (int i = 0; i < dict->count; i++) {
        if (strcasecmp(dict->words[i], word) == 0) {
            return 1; // Word is found in the dictionary
        }
    }
    return 0; // Not found!
}

void checkSpelling(Dictionary *dict) {
    char input[MAX_INPUT_LENGTH];

    printf("Oops! Enter your text below (Type 'exit' to quit):\n");

    while (1) {
        printf("> "); // Provide a prompt
        fgets(input, MAX_INPUT_LENGTH, stdin);
        
        if (strncmp(input, "exit", 4) == 0) {
            printf("Exiting the spell checker. Goodbye!\n");
            break;
        }

        // Tokenize the input text
        char *token = strtok(input, " \n");
        while (token != NULL) {
            if (!isWordInDictionary(dict, token)) {
                printf("Eek! The word '%s' is not correct. Maybe you meant:\n", token);
                // Here, we provide a simplistic suggestion
                for (int i = 0; i < dict->count; i++) {
                    if (strncasecmp(dict->words[i], token, 3) == 0) {
                        printf(" - %s\n", dict->words[i]);
                    }
                }
            } else {
                printf("Hooray! The word '%s' is spelled correctly.\n", token);
            }
            token = strtok(NULL, " \n");
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uh-oh! Usage: %s <dictionary_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Dictionary dict;
    loadDictionary(&dict, argv[1]);
    checkSpelling(&dict);

    return EXIT_SUCCESS;
}