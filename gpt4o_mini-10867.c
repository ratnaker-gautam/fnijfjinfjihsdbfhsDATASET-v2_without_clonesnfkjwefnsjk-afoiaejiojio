//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1024
#define DICTIONARY_FILE "dictionary.txt"

int load_dictionary(char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(DICTIONARY_FILE, "r");
    if (file == NULL) {
        printf("Could not open dictionary file.\n");
        return 0;
    }

    int word_count = 0;
    while (fgets(dictionary[word_count], MAX_WORD_LENGTH, file) != NULL) {
        dictionary[word_count][strcspn(dictionary[word_count], "\n")] = '\0'; // Remove newline
        word_count++;
    }

    fclose(file);
    return word_count;
}

int check_word(char *word, char dictionary[][MAX_WORD_LENGTH], int dict_word_count) {
    for (int i = 0; i < dict_word_count; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

void to_lowercase(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }
}

void spell_check(char *sentence, char dictionary[][MAX_WORD_LENGTH], int dict_word_count) {
    char *token = strtok(sentence, " ");
    int misspelled_count = 0;

    while (token != NULL) {
        char word[MAX_WORD_LENGTH];
        strcpy(word, token);
        to_lowercase(word);

        if (!check_word(word, dictionary, dict_word_count)) {
            printf("Misspelled word: \"%s\"\n", token);
            misspelled_count++;
        }
        token = strtok(NULL, " ");
    }

    if (misspelled_count == 0) {
        printf("No misspelled words found.\n");
    }
}

int main() {
    char dictionary[1000][MAX_WORD_LENGTH]; // Assuming a dictionary can have 1000 words
    int dict_word_count = load_dictionary(dictionary);
    if (dict_word_count == 0) {
        return 1; // Exit if dictionary is not loaded
    }

    printf("Welcome to the spell checker!\n");
    printf("Please enter a sentence:\n");

    char input_sentence[MAX_LINE_LENGTH];
    fgets(input_sentence, MAX_LINE_LENGTH, stdin);
    
    spell_check(input_sentence, dictionary, dict_word_count);
    
    return 0;
}