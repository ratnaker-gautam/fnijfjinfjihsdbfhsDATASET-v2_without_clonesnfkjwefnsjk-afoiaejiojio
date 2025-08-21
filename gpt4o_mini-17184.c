//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICT_SIZE 10000
#define MAX_INPUT_SIZE 1000

typedef struct Dictionary {
    char words[MAX_DICT_SIZE][MAX_WORD_LENGTH];
    int word_count;
} Dictionary;

// Function to load the dictionary from a file
int load_dictionary(Dictionary *dict, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open dictionary file");
        return -1;
    }
    
    dict->word_count = 0;
    while (fgets(dict->words[dict->word_count], MAX_WORD_LENGTH, file) != NULL) {
        // Remove newline character
        dict->words[dict->word_count][strcspn(dict->words[dict->word_count], "\n")] = '\0';
        dict->word_count++;
    }
    
    fclose(file);
    return 0;
}

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to check if a word exists in the dictionary
int is_word_in_dictionary(Dictionary *dict, const char *word) {
    for (int i = 0; i < dict->word_count; i++) {
        if (strcmp(dict->words[i], word) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to suggest similar words (very simplistic)
void suggest_words(Dictionary *dict, const char *input_word) {
    printf("Suggested corrections for '%s':\n", input_word);
    
    for (int i = 0; i < dict->word_count; i++) {
        if (abs((int)strlen(dict->words[i]) - (int)strlen(input_word)) <= 1) {
            printf("- %s\n", dict->words[i]);
        }
    }
}

// Function to check the spelling of a text
void check_spelling(Dictionary *dict, const char *text) {
    char word[MAX_WORD_LENGTH];
    const char *delimiter = " ,.-;!?\n";
    char *token = strtok((char *)text, delimiter);
    
    while (token != NULL) {
        to_lowercase(token);
        if (!is_word_in_dictionary(dict, token)) {
            printf("'%s' is misspelled!\n", token);
            suggest_words(dict, token);
        }
        token = strtok(NULL, delimiter);
    }
}

int main() {
    Dictionary dict;
    const char *dictionary_file = "dictionary.txt";
    
    // Load the dictionary
    if (load_dictionary(&dict, dictionary_file) != 0) {
        return EXIT_FAILURE;
    }
    
    // Input text to be checked
    char input_text[MAX_INPUT_SIZE];
    printf("Enter text for spell checking (Type 'exit' to quit):\n");
    
    while (1) {
        fgets(input_text, MAX_INPUT_SIZE, stdin);
        
        // Check for exit condition
        if (strcmp(input_text, "exit\n") == 0) {
            break;
        }
        
        // Check the spelling
        check_spelling(&dict, input_text);
    }
    
    return EXIT_SUCCESS;
}