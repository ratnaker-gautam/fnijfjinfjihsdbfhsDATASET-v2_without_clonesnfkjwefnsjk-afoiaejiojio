//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_FILE "dictionary.txt"
#define MAX_WORDS 1000

// Function to convert a string to lowercase
void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to load dictionary words into an array
int load_dictionary(char words[MAX_WORDS][MAX_WORD_LENGTH]) {
    FILE *file = fopen(DICTIONARY_FILE, "r");
    if (file == NULL) {
        perror("Could not open dictionary file");
        exit(EXIT_FAILURE);
    }

    int count = 0;
    while (fscanf(file, " %99s", words[count]) == 1 && count < MAX_WORDS) {
        to_lower_case(words[count]); // Convert the word to lowercase
        count++;
    }
    fclose(file);
    return count;
}

// Function to check if a word exists in the dictionary
int check_word(const char *word, char words[MAX_WORDS][MAX_WORD_LENGTH], int word_count) {
    for (int i = 0; i < word_count; i++) {
        if (strcmp(word, words[i]) == 0) {
            return 1; // Found the word
        }
    }
    return 0; // Word not found
}

// Function to perform spell checking on input text
void spell_check(const char *input_text, char words[MAX_WORDS][MAX_WORD_LENGTH], int word_count) {
    char *text_copy = strdup(input_text); // Duplicate the input text
    char *token = strtok(text_copy, " \n"); // Tokenize the input text
    int found_error = 0;

    while (token) {
        char word[MAX_WORD_LENGTH];
        strncpy(word, token, MAX_WORD_LENGTH - 1);
        word[MAX_WORD_LENGTH - 1] = '\0'; // Null-terminate the string
        to_lower_case(word); // Convert the token to lowercase
        
        // Check if the word is in the dictionary
        if (!check_word(word, words, word_count)) {
            printf("Spelling error: %s\n", word);
            found_error = 1;
        }

        token = strtok(NULL, " \n"); // Get the next token
    }

    if (!found_error) {
        printf("No spelling errors found!\n");
    }

    free(text_copy); // Free the duplicated text
}

int main() {
    char dictionary[MAX_WORDS][MAX_WORD_LENGTH];
    int word_count = load_dictionary(dictionary);

    char input_text[1024];
    printf("Enter text to spell check:\n");
    fgets(input_text, sizeof(input_text), stdin);

    spell_check(input_text, dictionary, word_count);
    
    return 0;
}