//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int find_word(WordFrequency *word_array, int total_words, const char *word) {
    for (int i = 0; i < total_words; i++) {
        if (strcmp(word_array[i].word, word) == 0) {
            return i; // Return the index of the found word
        }
    }
    return -1; // Word not found
}

void add_word(WordFrequency *word_array, int *total_words, const char *word) {
    int index = find_word(word_array, *total_words, word);
    if (index != -1) {
        // If the word is found, increment its count
        word_array[index].count++;
    } else {
        // If the word is new, add it to the array
        strcpy(word_array[*total_words].word, word);
        word_array[*total_words].count = 1;
        (*total_words)++;
    }
}

void clean_word(char *word) {
    // Convert to lowercase and remove punctuation
    int length = strlen(word);
    int j = 0;
    for (int i = 0; i < length; i++) {
        if (isalpha(word[i])) {
            word[j++] = tolower(word[i]);
        }
    }
    word[j] = '\0';
}

void print_word_frequencies(WordFrequency *word_array, int total_words) {
    printf("\nWord Frequencies:\n");
    for (int i = 0; i < total_words; i++) {
        printf("%s: %d\n", word_array[i].word, word_array[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    WordFrequency word_array[MAX_WORDS];
    int total_words = 0;
    char word[MAX_WORD_LENGTH];

    while (fscanf(file, "%99s", word) != EOF) {
        clean_word(word);
        if (strlen(word) > 0) { // Only process non-empty words
            add_word(word_array, &total_words, word);
        }
    }

    fclose(file);
    print_word_frequencies(word_array, total_words);
    
    return EXIT_SUCCESS;
}