//MISTRAL-7B DATASET v1.0 Category: Spell checking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define DICTIONARY_SIZE 100000
#define TEXT_BUFFER_SIZE 1024
#define WORD_BUFFER_SIZE 32

// Function to load dictionary into a hash table
void load_dictionary(const char *filename, bool dictionary[][WORD_BUFFER_SIZE]) {
    FILE *file = fopen(filename, "r");
    char word[WORD_BUFFER_SIZE];
    int i, hash;

    for (i = 0; i < DICTIONARY_SIZE; i++) {
        memset(dictionary[i], 0, WORD_BUFFER_SIZE);
    }

    while (fscanf(file, "%s", word) != EOF) {
        for (i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }

        hash = hash_function(word, strlen(word));
        strcpy(dictionary[hash], word);
    }

    fclose(file);
}

// Function to calculate hash value
int hash_function(const char *word, int length) {
    int hash = 0;

    for (int i = 0; i < length; i++) {
        hash += tolower(word[i]) * (i + 31);
    }

    return hash % DICTIONARY_SIZE;
}

// Function to check if a word is in the dictionary
bool is_valid_word(const char *word, bool dictionary[][WORD_BUFFER_SIZE]) {
    int hash = hash_function(word, strlen(word));

    for (int i = 0; i < strlen(dictionary[hash]); i++) {
        if (strcmp(word, dictionary[hash]) == 0) {
            return true;
        }
    }

    return false;
}

// Function to read text file and check spelling
void check_spelling(const char *filename, bool dictionary[][WORD_BUFFER_SIZE]) {
    FILE *file = fopen(filename, "r");
    char text_buffer[TEXT_BUFFER_SIZE];
    char word[WORD_BUFFER_SIZE];
    int length;
    bool misspelled_word[WORD_BUFFER_SIZE];

    while (fgets(text_buffer, TEXT_BUFFER_SIZE, file)) {
        char *token = strtok(text_buffer, " ");

        while (token != NULL) {
            length = strlen(token);

            // Check if word is in the dictionary
            if (!is_valid_word(token, dictionary)) {
                printf("Misspelled word: %s\n", token);
            }

            // Initialize misspelled_word array for next word
            memset(misspelled_word, 0, WORD_BUFFER_SIZE);

            token = strtok(NULL, " ");
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <text_file>\n", argv[0]);
        return 1;
    }

    bool dictionary[DICTIONARY_SIZE][WORD_BUFFER_SIZE];

    load_dictionary("dictionary.txt", dictionary);
    check_spelling(argv[1], dictionary);

    return 0;
}