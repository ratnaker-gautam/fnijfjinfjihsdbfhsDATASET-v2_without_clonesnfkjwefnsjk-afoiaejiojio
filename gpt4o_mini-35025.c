//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1024
#define MAX_DICTIONARY_SIZE 10000

// Function prototypes
void to_lowercase(char *word);
int load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]);
int is_word_in_dictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictionary_size);
void spell_check_file(const char *filename, char dictionary[][MAX_WORD_LENGTH], int dictionary_size);
void extract_words_from_line(char *line, char dictionary[][MAX_WORD_LENGTH], int dictionary_size);

int main() {
    char dictionary[MAX_DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dictionary_size = load_dictionary("dictionary.txt", dictionary);
    
    if (dictionary_size < 0) {
        fprintf(stderr, "Failed to load dictionary. Please ensure 'dictionary.txt' is present.\n");
        return EXIT_FAILURE;
    }
    
    printf("The great detective Sherlock Holmes will now unveil the mysteries of spelling...\n");
    spell_check_file("mystery_letter.txt", dictionary, dictionary_size);
    
    return EXIT_SUCCESS;
}

void to_lowercase(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower((unsigned char)word[i]);
    }
}

int load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) return -1;

    int count = 0;
    while (fscanf(file, "%99s", dictionary[count]) == 1 && count < MAX_DICTIONARY_SIZE) {
        to_lowercase(dictionary[count]);
        count++;
    }

    fclose(file);
    return count;
}

int is_word_in_dictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dictionary_size) {
    for (int i = 0; i < dictionary_size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Word found in dictionary
        }
    }
    return 0; // Word not found
}

void extract_words_from_line(char *line, char dictionary[][MAX_WORD_LENGTH], int dictionary_size) {
    char *token = strtok(line, " ,.;:\n");
    while (token) {
        char word[MAX_WORD_LENGTH];
        strncpy(word, token, sizeof(word) - 1);
        word[sizeof(word) - 1] = '\0';
        
        to_lowercase(word);
        if (strlen(word) > 0 && !is_word_in_dictionary(word, dictionary, dictionary_size)) {
            printf("Alas! The word '%s' appears to be misspelled.\n", word);
        }
        token = strtok(NULL, " ,.;:\n");
    }
}

void spell_check_file(const char *filename, char dictionary[][MAX_WORD_LENGTH], int dictionary_size) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open the file: %s\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        extract_words_from_line(line, dictionary, dictionary_size);
    }

    fclose(file);
    printf("The examination of the letter has concluded, dear Watson.\n");
}