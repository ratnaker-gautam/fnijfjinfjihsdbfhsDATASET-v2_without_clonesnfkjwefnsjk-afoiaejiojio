//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Function to load a dictionary from a file
int load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open dictionary file: %s\n", filename);
        return 0;
    }

    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file) && count < MAX_WORDS) {
        // Remove newline character
        dictionary[count][strcspn(dictionary[count], "\n")] = 0;
        count++;
    }

    fclose(file);
    return count;
}

// Function to check if a word is in the dictionary
int is_word_in_dictionary(const char *word, char dictionary[][MAX_WORD_LENGTH], int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Found
        }
    }
    return 0; // Not found
}

// Function to perform simple spell checking on an input text
void spell_check_text(const char *text, char dictionary[][MAX_WORD_LENGTH], int dict_size) {
    char word[MAX_WORD_LENGTH];
    const char *p = text;
    while (*p) {
        // Skip spaces and punctuation
        while (*p && !isalnum(*p)) {
            p++;
        }

        // Read the next word
        int idx = 0;
        while (*p && isalnum(*p) && idx < MAX_WORD_LENGTH - 1) {
            word[idx++] = *p++;
        }
        word[idx] = '\0'; // Null-terminate the word

        // Check if the word is valid
        if (idx > 0 && !is_word_in_dictionary(word, dictionary, dict_size)) {
            printf("Misspelled: %s\n", word);
        }
    }
}

// Function to load a text file and return its content
char *load_text_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open text file: %s\n", filename);
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    char *text = malloc(file_size + 1);
    if (!text) {
        fclose(file);
        fprintf(stderr, "Memory allocation failed\n");
        return NULL;
    }

    fread(text, 1, file_size, file);
    text[file_size] = '\0'; // Null terminate
    fclose(file);
    return text;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return 1;
    }

    // Load the dictionary
    char dictionary[MAX_WORDS][MAX_WORD_LENGTH];
    int dict_size = load_dictionary(argv[1], dictionary);
    if (dict_size == 0) {
        return 1;
    }

    // Load the text to be checked
    char *text = load_text_file(argv[2]);
    if (!text) {
        return 1;
    }

    // Perform spell check
    printf("Spell checking the text:\n");
    spell_check_text(text, dictionary, dict_size);

    // Clean up
    free(text);
    return 0;
}