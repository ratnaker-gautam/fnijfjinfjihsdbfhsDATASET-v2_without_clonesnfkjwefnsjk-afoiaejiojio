//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int word_exists(WordCount *words, int num_words, const char *word) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i; // Return index if exists
        }
    }
    return -1; // Indicates not found
}

void count_word_frequency(FILE *file, WordCount *words, int *num_words) {
    char buffer[MAX_WORD_LENGTH];
    
    while (fscanf(file, "%99s", buffer) == 1) {
        to_lowercase(buffer); // Ensure uniformity
        int index = word_exists(words, *num_words, buffer);
        
        if (index != -1) {
            words[index].count++; // Increment count if word exists
        } else {
            // New word discovered, add to list
            strcpy(words[*num_words].word, buffer);
            words[*num_words].count = 1;
            (*num_words)++;
        }
    }
}

void print_word_frequencies(WordCount *words, int num_words) {
    printf("Word Frequency Count:\n");
    printf("----------------------\n");
    
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }
    
    WordCount words[MAX_WORDS];
    int num_words = 0;
    
    count_word_frequency(file, words, &num_words);
    
    fclose(file); // Close file after reading
    
    print_word_frequencies(words, num_words);
    
    return EXIT_SUCCESS;
}