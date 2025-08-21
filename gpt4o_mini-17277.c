//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordCount;

int add_word(WordCount wordCounts[], int wordCountSize, const char *word) {
    for (int i = 0; i < wordCountSize; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].frequency++;
            return wordCountSize; // Return existing size
        }
    }

    // If word is not found, add it to the list
    strcpy(wordCounts[wordCountSize].word, word);
    wordCounts[wordCountSize].frequency = 1;

    return wordCountSize + 1; // Return new size
}

void print_word_frequencies(const WordCount wordCounts[], int wordCountSize) {
    printf("\nWord Frequency Count:\n");
    printf("----------------------\n");
    
    for (int i = 0; i < wordCountSize; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].frequency);
    }
}

void to_lowercase(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }
}

int is_valid_word_char(char c) {
    return isalpha(c) || c == '\'';
}

void process_text(FILE *file) {
    WordCount wordCounts[MAX_WORDS];
    int wordCountSize = 0;
    char word[MAX_WORD_LENGTH];
    int index = 0;

    while (1) {
        int c = fgetc(file);
        
        if (feof(file)) {
            break; // End of file
        }

        if (is_valid_word_char(c)) {
            // Collect characters to form a word
            if (index < MAX_WORD_LENGTH - 1) {
                word[index++] = (char)c; // Add character to word
            }
        } else {
            // End of a word
            if (index > 0) {
                word[index] = '\0'; // Null-terminate the string
                to_lowercase(word); // Convert to lowercase
                wordCountSize = add_word(wordCounts, wordCountSize, word);
                index = 0; // Reset index for next word
            }
        }
    }

    // Handle the last word if file didn't end with a delimiter
    if (index > 0) {
        word[index] = '\0';
        to_lowercase(word);
        wordCountSize = add_word(wordCounts, wordCountSize, word);
    }

    print_word_frequencies(wordCounts, wordCountSize);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    process_text(file);
    fclose(file);

    return EXIT_SUCCESS;
}