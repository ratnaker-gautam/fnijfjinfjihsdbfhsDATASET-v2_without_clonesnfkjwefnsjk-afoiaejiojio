//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

typedef struct Dictionary {
    char words[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int count;
} Dictionary;

void load_dictionary(Dictionary *dict, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open dictionary file: %s\n", filename);
        exit(EXIT_FAILURE);
    }
    
    dict->count = 0;
    while (fgets(dict->words[dict->count], MAX_WORD_LENGTH, file) && dict->count < DICTIONARY_SIZE) {
        dict->words[dict->count][strcspn(dict->words[dict->count], "\n")] = '\0'; // Remove newline
        dict->count++;
    }

    fclose(file);
}

bool is_word_correct(const Dictionary *dict, const char *word) {
    for (int i = 0; i < dict->count; i++) {
        if (strcasecmp(dict->words[i], word) == 0) {
            return true;
        }
    }
    return false;
}

void suggest_corrections(const Dictionary *dict, const char *word) {
    printf("Suggestions for '%s':\n", word);
    for (int i = 0; i < dict->count; i++) {
        if (strncmp(dict->words[i], word, 1) == 0) {
            printf(" - %s\n", dict->words[i]);
        }
    }
}

void check_spelling(const Dictionary *dict) {
    char word[MAX_WORD_LENGTH];
    printf("Enter words to check (type 'exit' to quit):\n");
    while (true) {
        printf("> ");
        scanf("%s", word);
        
        if (strcasecmp(word, "exit") == 0) {
            break;
        }

        if (is_word_correct(dict, word)) {
            printf("'%s' is spelled correctly.\n", word);
        } else {
            printf("'%s' is misspelled.\n", word);
            suggest_corrections(dict, word);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <dictionary_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Dictionary dictionary;
    load_dictionary(&dictionary, argv[1]);
    check_spelling(&dictionary);

    return EXIT_SUCCESS;
}