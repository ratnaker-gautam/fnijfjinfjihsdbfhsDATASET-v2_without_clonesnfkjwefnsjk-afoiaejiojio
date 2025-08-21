//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

// Function to load words from a dictionary file into an array
int load_dictionary(const char *filename, char dictionary[MAX_WORDS][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open the dictionary file");
        exit(EXIT_FAILURE);
    }

    int count = 0;
    while (fgets(dictionary[count], MAX_WORD_LENGTH, file) != NULL) {
        // Remove newline character from the end, if exists
        dictionary[count][strcspn(dictionary[count], "\n")] = 0; 
        count++;

        if (count >= MAX_WORDS) {
            printf("Warning: Maximum number of words exceeded.\n");
            break;
        }
    }
    fclose(file);
    return count;
}

// Function to check if a word exists in the dictionary
bool is_word_in_dictionary(const char *word, char dictionary[MAX_WORDS][MAX_WORD_LENGTH], int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return true;
        }
    }
    return false;
}

// Function to split input text into words
int split_text_into_words(const char *text, char words[MAX_WORDS][MAX_WORD_LENGTH]) {
    int count = 0;
    char *text_copy = strdup(text);  // Duplicate the text as strtok modifies the string

    char *token = strtok(text_copy, " ,.-;:\n");
    while (token != NULL) {
        if (count < MAX_WORDS) {
            strncpy(words[count], token, MAX_WORD_LENGTH - 1);
            words[count][MAX_WORD_LENGTH - 1] = '\0';  // Ensure null-termination
            count++;
        } else {
            printf("Warning: Max words limit reached while splitting text.\n");
            break;
        }
        token = strtok(NULL, " ,.-;:\n");
    }
    free(text_copy);
    return count;
}

// Main spell checker function
void spell_checker(const char *input_text, char dictionary[MAX_WORDS][MAX_WORD_LENGTH], int dict_size) {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int word_count = split_text_into_words(input_text, words);

    printf("Spell Checking Results:\n");
    for (int i = 0; i < word_count; i++) {
        if (!is_word_in_dictionary(words[i], dictionary, dict_size)) {
            printf("Misspelled: %s\n", words[i]);
        }
    }
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <text_to_check>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char dictionary[MAX_WORDS][MAX_WORD_LENGTH];
    int dict_size = load_dictionary(argv[1], dictionary);
    const char *input_text = argv[2];
    
    spell_checker(input_text, dictionary, dict_size);

    return EXIT_SUCCESS;
}