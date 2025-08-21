//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define DICTIONARY_SIZE 100

typedef struct {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} DictionaryEntry;

DictionaryEntry dictionary[DICTIONARY_SIZE];
int entry_count = 0;

void load_dictionary(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open dictionary file");
        exit(EXIT_FAILURE);
    }

    // Read pairs of words
    while (fscanf(file, "%19s %19s", dictionary[entry_count].english, dictionary[entry_count].alien) == 2) {
        entry_count++;
        if (entry_count >= DICTIONARY_SIZE) {
            printf("Warning: dictionary size limit reached.\n");
            break;
        }
    }

    fclose(file);
}

const char* translate_to_alien(const char *word) {
    for (int i = 0; i < entry_count; i++) {
        if (strcmp(dictionary[i].english, word) == 0) {
            return dictionary[i].alien;
        }
    }
    return "UNKNOWN_WORD";
}

void translate_sentence(const char *sentence) {
    char *sentence_copy = strdup(sentence);
    char *word = strtok(sentence_copy, " ");
    while (word != NULL) {
        const char *alien_word = translate_to_alien(word);
        printf("%s ", alien_word);
        word = strtok(NULL, " ");
    }
    printf("\n");
    free(sentence_copy);
}

void display_instructions() {
    printf("Welcome to the Alien Language Translator!\n");
    printf("Instructions:\n");
    printf("1. Type a sentence to translate into Alien Language.\n");
    printf("2. Type 'exit' to quit the program.\n");
}

int main() {
    load_dictionary("dictionary.txt");
    display_instructions();

    char input_sentence[256];

    while (1) {
        printf("Enter a sentence: ");
        fgets(input_sentence, sizeof(input_sentence), stdin);
        input_sentence[strcspn(input_sentence, "\n")] = 0; // Remove newline character

        if (strcmp(input_sentence, "exit") == 0) {
            break;
        }

        printf("Translated to Alien Language: ");
        translate_sentence(input_sentence);
    }

    return 0;
}