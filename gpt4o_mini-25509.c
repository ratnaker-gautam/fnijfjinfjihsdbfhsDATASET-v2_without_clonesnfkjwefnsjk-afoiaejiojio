//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WORD_SIZE 100
#define MAX_WORDS 1000

// Structure for a dictionary word
typedef struct {
    char word[WORD_SIZE];
} DictionaryWord;

// Function to load words from a file into the dictionary
int load_dictionary(const char *filename, DictionaryWord *dictionary) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open dictionary file");
        return -1;
    }

    int count = 0;
    while (fgets(dictionary[count].word, WORD_SIZE, file) != NULL) {
        // Remove newline character if present
        dictionary[count].word[strcspn(dictionary[count].word, "\n")] = '\0';
        count++;
        if (count >= MAX_WORDS) {
            break; // Prevent exceeding the word limit
        }
    }

    fclose(file);
    return count;
}

// Function to check if a word exists in the dictionary
int check_word(const char *word, DictionaryWord *dictionary, int dictionary_size) {
    for (int i = 0; i < dictionary_size; i++) {
        if (strcasecmp(dictionary[i].word, word) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to perform spell check on given text
void spell_check(const char *text, DictionaryWord *dictionary, int dictionary_size) {
    char *text_copy = strdup(text);
    char *word = strtok(text_copy, " ,.!?;:\n");
    
    while (word != NULL) {
        if (!check_word(word, dictionary, dictionary_size)) {
            printf("Misspelled word: %s\n", word);
        }
        word = strtok(NULL, " ,.!?;:\n");
    }
    
    free(text_copy);
}

// Function to read input text from user
void read_input_text(char *input_text, size_t size) {
    printf("Enter text (end with empty line):\n");
    size_t total_length = 0;
    while (fgets(input_text + total_length, size - total_length, stdin)) {
        if (strcmp(input_text + total_length, "\n") == 0) {
            break; // End of input
        }
        total_length += strlen(input_text + total_length);
        if (total_length >= size) {
            break; // Prevent buffer overflow
        }
    }
}

int main() {
    DictionaryWord dictionary[MAX_WORDS];
    char input_text[1024];

    // Load dictionary
    int dictionary_size = load_dictionary("dictionary.txt", dictionary);
    if (dictionary_size < 0) {
        return 1; // Exit on error
    }

    // Read input text for spell checking
    read_input_text(input_text, sizeof(input_text));

    // Perform spell check
    spell_check(input_text, dictionary, dictionary_size);

    return 0;
}