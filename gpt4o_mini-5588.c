//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000
#define DICTIONARY_SIZE 10000

// Function to read the dictionary into an array
int load_dictionary(const char *filename, char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open dictionary file.\n");
        return 0;
    }

    int word_count = 0;
    while (fgets(dictionary[word_count], MAX_WORD_LENGTH, file) != NULL) {
        // Remove newline character from the end
        dictionary[word_count][strcspn(dictionary[word_count], "\n")] = 0;
        word_count++;
        if (word_count >= DICTIONARY_SIZE) {
            break; // Avoid buffer overflow
        }
    }
    fclose(file);
    return word_count;
}

// Function to check the spelling of a word
int check_spelling(const char *word, char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH], int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return 1; // Found the word in dictionary
        }
    }
    return 0; // Word not found
}

// Function to suggest similar words (for simplicity, checking for words that start with the same letter)
void suggest_words(const char *word, char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH], int dict_size) {
    printf("Did you mean:\n");
    for (int i = 0; i < dict_size; i++) {
        if (dictionary[i][0] == word[0] && strlen(dictionary[i]) > 2) {
            printf(" - %s\n", dictionary[i]);
        }
    }
}

// Main function to perform spell checking
int main(int argc, char *argv[]) {
    // Ensure the user provides the dictionary file and words to check
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <word1> [word2] ... [wordN]\n", argv[0]);
        return 1;
    }

    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dict_size = load_dictionary(argv[1], dictionary);
    if (dict_size == 0) {
        return 1; // Failed to load dictionary
    }

    // Check each word provided in command-line arguments
    for (int i = 2; i < argc; i++) {
        const char *word_to_check = argv[i];
        if (!check_spelling(word_to_check, dictionary, dict_size)) {
            printf("'%s' is not spelled correctly.\n", word_to_check);
            suggest_words(word_to_check, dictionary, dict_size);
        } else {
            printf("'%s' is spelled correctly.\n", word_to_check);
        }
    }

    return 0;
}