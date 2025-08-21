//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

// Function to load dictionary words into an array
int load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]);

// Function to check if a word exists in the dictionary
int check_word(const char *word, char dictionary[][MAX_WORD_LENGTH], int dict_size);

// Function to convert a string to lowercase
void to_lowercase(char *str);

// Function to read input text and check for spelling errors
void check_spelling(const char *text, char dictionary[][MAX_WORD_LENGTH], int dict_size);

// Helper function to strip punctuation from a word
void strip_punctuation(char *word);

int main() {
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    const char *filename = "dictionary.txt";
    
    // Load dictionary
    int dict_size = load_dictionary(filename, dictionary);
    if (dict_size < 0) {
        printf("Error loading dictionary\n");
        return EXIT_FAILURE;
    }

    // Get input from the user
    printf("Enter a text to check for spelling errors (type 'END' to finish):\n");
    char text[1000];
    char buffer[100];
    while (1) {
        fgets(buffer, sizeof(buffer), stdin);
        if (strncmp(buffer, "END", 3) == 0) break;
        strcat(text, buffer);
    }

    // Check spelling
    check_spelling(text, dictionary, dict_size);

    return EXIT_SUCCESS;
}

int load_dictionary(const char *filename, char dictionary[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return -1; // Error: dictionary file does not exist
    }

    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file)) {
        // Remove newline character
        dictionary[count][strcspn(dictionary[count], "\n")] = 0;
        count++;
        if (count >= DICTIONARY_SIZE) {
            break; // Prevent overflow
        }
    }
    
    fclose(file);
    return count;
}

int check_word(const char *word, char dictionary[][MAX_WORD_LENGTH], int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Found in dictionary
        }
    }
    return 0; // Not found
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void check_spelling(const char *text, char dictionary[][MAX_WORD_LENGTH], int dict_size) {
    // Tokenize the input text and check each word
    char *temp_text = strdup(text); // Make a modifiable copy of the text
    strtok(temp_text, " ");
    
    char word[MAX_WORD_LENGTH];
    while (strtok(NULL, " ") != NULL) {
        // Get the next word
        sscanf(strtok(NULL, " "), "%s", word);
        strip_punctuation(word);
        
        // Check if the word is in the dictionary
        to_lowercase(word);
        if (!check_word(word, dictionary, dict_size)) {
            printf("Misspelled word: %s\n", word);
        }
    }
    free(temp_text);
}

void strip_punctuation(char *word) {
    char *p = word;
    while (*p) {
        if (ispunct((unsigned char)*p) || isspace((unsigned char)*p))
            *p = '\0'; // Null-terminate at the first non-letter character
        else
            p++;
    }
}