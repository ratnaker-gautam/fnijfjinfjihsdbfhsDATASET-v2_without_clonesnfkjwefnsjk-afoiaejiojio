//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define DICTIONARY_SIZE 10000

// Function to convert a word to lowercase
void to_lowercase(char *word) {
    for(int i = 0; word[i]; i++) {
        word[i] = tolower((unsigned char) word[i]);
    }
}

// Function to load the dictionary into memory
int load_dictionary(const char *filename, char dictionary[DICTIONARY_SIZE][MAX_WORD_LEN]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening dictionary file.\n");
        return 0;
    }
    
    int count = 0;
    while (count < DICTIONARY_SIZE && fscanf(file, "%99s", dictionary[count]) == 1) {
        to_lowercase(dictionary[count]);
        count++;
    }
    
    fclose(file);
    return count; // returns total words loaded into dictionary
}

// Function to check if a word exists in the dictionary
int check_word(const char *word, char dictionary[DICTIONARY_SIZE][MAX_WORD_LEN], int dict_size) {
    for(int i = 0; i < dict_size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // word found
        }
    }
    return 0; // word not found
}

// Function to check the spelling of words in the text file
void spell_check(const char *filename, char dictionary[DICTIONARY_SIZE][MAX_WORD_LEN], int dict_size) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file for spell check.\n");
        return;
    }

    char word[MAX_WORD_LEN];
    while (fscanf(file, "%99s", word) == 1) {
        to_lowercase(word);
        if (!check_word(word, dictionary, dict_size)) {
            printf("Misspelled: %s\n", word);
        }
    }
    
    fclose(file);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return 1;
    }

    char dictionary[DICTIONARY_SIZE][MAX_WORD_LEN];
    int dict_size = load_dictionary(argv[1], dictionary);
    
    if (dict_size > 0) {
        printf("Loaded %d words from the dictionary.\n", dict_size);
        spell_check(argv[2], dictionary, dict_size);
    } else {
        printf("No words were loaded from the dictionary.\n");
        return 1;
    }

    return 0;
}