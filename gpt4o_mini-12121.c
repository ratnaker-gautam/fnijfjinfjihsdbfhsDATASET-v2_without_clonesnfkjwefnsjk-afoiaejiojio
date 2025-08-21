//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_DICT_SIZE 10000

// Function to convert a word to lowercase
void to_lowercase(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }
}

// Function to check if a word exists in the dictionary
int is_word_in_dict(const char *word, char dict[][MAX_WORD_LENGTH], int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(word, dict[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

// Function to load the dictionary from a file
int load_dictionary(const char *filename, char dict[][MAX_WORD_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open dictionary file %s\n", filename);
        return 0;
    }
    
    int count = 0;
    while (fgets(dict[count], MAX_WORD_LENGTH, file) && count < MAX_DICT_SIZE) {
        // Remove newline character if present
        dict[count][strcspn(dict[count], "\n")] = 0;
        to_lowercase(dict[count]);
        count++;
    }
    fclose(file);
    return count;
}

// Function to check the spelling of words in a given text file
void check_spelling(const char *text_filename, char dict[][MAX_WORD_LENGTH], int dict_size) {
    FILE *file = fopen(text_filename, "r");
    if (file == NULL) {
        printf("Error: Could not open text file %s\n", text_filename);
        return;
    }
    
    char word[MAX_WORD_LENGTH];
    int line_no = 1;
    while (fscanf(file, "%s", word) != EOF) {
        // Remove punctuation from the word
        char *ptr = word;
        while (*ptr) {
            if (ispunct(*ptr)) {
                *ptr = '\0'; // Replace punctuation with null termination
                break;
            }
            ptr++;
        }

        // Convert to lowercase for comparison
        to_lowercase(word);
        
        // Check if word is in dictionary
        if (!is_word_in_dict(word, dict, dict_size)) {
            printf("Misspelled word: '%s' on line %d\n", word, line_no);
        }

        // Check for line breaks to keep track of line numbers
        if (strchr(word, '\n')) {
            line_no++;
        }
    }
    
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char dictionary[MAX_DICT_SIZE][MAX_WORD_LENGTH];
    int dict_size = load_dictionary(argv[1], dictionary);
    if (dict_size == 0) {
        return EXIT_FAILURE;
    }
    
    check_spelling(argv[2], dictionary, dict_size);
    
    return EXIT_SUCCESS;
}