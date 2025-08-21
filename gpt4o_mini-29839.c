//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 100
#define DICT_SIZE 10000
#define BUFFER_SIZE 1024

// Function prototypes
int load_dictionary(const char *filename, char **dictionary);
int check_spelling(char **dictionary, int dict_size, const char *word);
void to_lower_case(char *str);

int main() {
    // Load the dictionary
    char *dictionary[DICT_SIZE];
    int dict_size = load_dictionary("dictionary.txt", dictionary);
    if (dict_size < 0) {
        printf("Error loading dictionary.\n");
        return 1;
    }

    // Open input file
    FILE *input_file = fopen("input.txt", "r");
    if (!input_file) {
        printf("Error opening input file.\n");
        return 1;
    }

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, BUFFER_SIZE, input_file)) {
        char *word = strtok(buffer, " \n");
        while (word) {
            char lower_word[MAX_WORD_LEN];
            strncpy(lower_word, word, MAX_WORD_LEN);
            lower_word[MAX_WORD_LEN-1] = '\0'; // Ensure null-termination
            to_lower_case(lower_word);

            if (check_spelling(dictionary, dict_size, lower_word) == 0) {
                printf("Misspelled: %s\n", lower_word);
            }

            word = strtok(NULL, " \n");
        }
    }

    fclose(input_file);

    // Free the dictionary
    for (int i = 0; i < dict_size; i++) {
        free(dictionary[i]);
    }

    return 0;
}

// Load the dictionary from a file
int load_dictionary(const char *filename, char **dictionary) {
    FILE *file = fopen(filename, "r");
    if (!file) return -1;

    char word[MAX_WORD_LEN];
    int count = 0;

    while (count < DICT_SIZE && fgets(word, MAX_WORD_LEN, file)) {
        word[strcspn(word, "\n")] = 0; // Remove newline
        dictionary[count] = malloc(strlen(word) + 1);
        strcpy(dictionary[count], word);
        count++;
    }

    fclose(file);
    return count;
}

// Check spelling against the dictionary
int check_spelling(char **dictionary, int dict_size, const char *word) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(dictionary[i], word) == 0) {
            return 1;
        }
    }
    return 0;
}

// Convert string to lowercase
void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}