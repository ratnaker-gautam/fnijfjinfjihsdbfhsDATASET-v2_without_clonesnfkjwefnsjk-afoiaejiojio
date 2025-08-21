//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

// Function to check if a word is in the dictionary
int is_word_in_dictionary(char *word, char **dictionary, int num_words) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

// Function to check if a word is a valid spelling variation
int is_valid_spelling_variation(char *word, char **dictionary, int num_words) {
    // Check if the word is one letter off from any word in the dictionary
    for (int i = 0; i < num_words; i++) {
        int num_differences = 0;
        for (int j = 0; j < strlen(word); j++) {
            if (word[j] != dictionary[i][j]) {
                num_differences++;
            }
        }

        if (num_differences == 1) {
            return 1;
        }
    }

    return 0;
}

// Function to check if a word is spelled correctly
int is_word_spelled_correctly(char *word, char **dictionary, int num_words) {
    // Check if the word is in the dictionary
    if (is_word_in_dictionary(word, dictionary, num_words)) {
        return 1;
    }

    // Check if the word is a valid spelling variation
    if (is_valid_spelling_variation(word, dictionary, num_words)) {
        return 1;
    }

    return 0;
}

// Function to load the dictionary from a file
char **load_dictionary(char *filename, int *num_words) {
    // Open the file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return NULL;
    }

    // Get the number of words in the file
    *num_words = 0;
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file) != NULL) {
        (*num_words)++;
    }

    // Allocate memory for the dictionary
    char **dictionary = malloc(*num_words * sizeof(char *));
    if (dictionary == NULL) {
        perror("Error allocating memory for dictionary");
        return NULL;
    }

    // Read the words from the file into the dictionary
    rewind(file);
    for (int i = 0; i < *num_words; i++) {
        dictionary[i] = malloc(MAX_WORD_LENGTH);
        if (dictionary[i] == NULL) {
            perror("Error allocating memory for word");
            return NULL;
        }

        fgets(line, MAX_WORD_LENGTH, file);
        strcpy(dictionary[i], line);
    }

    // Close the file
    fclose(file);

    return dictionary;
}

// Function to free the memory allocated for the dictionary
void free_dictionary(char **dictionary, int num_words) {
    for (int i = 0; i < num_words; i++) {
        free(dictionary[i]);
    }

    free(dictionary);
}

int main() {
    // Load the dictionary from a file
    int num_words;
    char **dictionary = load_dictionary("dictionary.txt", &num_words);
    if (dictionary == NULL) {
        return 1;
    }

    // Get the word to check from the user
    char word[MAX_WORD_LENGTH];
    printf("Enter a word: ");
    scanf("%s", word);

    // Check if the word is spelled correctly
    if (is_word_spelled_correctly(word, dictionary, num_words)) {
        printf("%s is spelled correctly.\n", word);
    } else {
        printf("%s is not spelled correctly.\n", word);
    }

    // Free the memory allocated for the dictionary
    free_dictionary(dictionary, num_words);

    return 0;
}