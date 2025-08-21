//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 20000

char *dictionary[DICTIONARY_SIZE];

void load_dictionary(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open dictionary file: %s\n", filename);
        exit(EXIT_FAILURE);
    }
    char word[MAX_WORD_LENGTH];
    int i = 0;
    while (fscanf(file, "%99s", word) != EOF) {
        dictionary[i] = strdup(word);
        i++;
        if (i >= DICTIONARY_SIZE) break;
    }
    fclose(file);
}

int check_word(const char *word) {
    for (int i = 0; i < DICTIONARY_SIZE && dictionary[i] != NULL; i++) {
        if (strcasecmp(dictionary[i], word) == 0) {
            return 1; // Found the word
        }
    }
    return 0; // Word not found
}

void suggest_corrections(const char *word) {
    printf("Did you mean:\n");
    for (int i = 0; i < DICTIONARY_SIZE && dictionary[i] != NULL; i++) {
        if (strlen(dictionary[i]) > 0 && abs((int)strlen(dictionary[i]) - (int)strlen(word)) < 3) {
            int differences = 0;
            for (int j = 0; j < strlen(word) && j < strlen(dictionary[i]); j++) {
                if (word[j] != dictionary[i][j]) differences++;
            }
            differences += abs((int)strlen(word) - (int)strlen(dictionary[i]));
            if (differences < 3) {
                printf("- %s\n", dictionary[i]);
            }
        }
    }
}

void spell_check(const char *input) {
    char *token = strtok(input, " ");
    while (token != NULL) {
        if (!check_word(token)) {
            printf("Misspelled word: %s\n", token);
            suggest_corrections(token);
        }
        token = strtok(NULL, " ");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <dictionary_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    load_dictionary(argv[1]);

    char input[1024];
    printf("Enter text to spell check (Ctrl+D to end input):\n");
    
    while (fgets(input, sizeof(input), stdin) != NULL) {
        input[strcspn(input, "\n")] = '\0'; // Remove new line character
        spell_check(input);
    }

    for (int i = 0; i < DICTIONARY_SIZE && dictionary[i] != NULL; i++) {
        free(dictionary[i]);
    }

    return 0;
}