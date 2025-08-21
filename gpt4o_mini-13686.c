//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lowercase(char *str) {
    for(int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

int find_word(WordCount *wordCounts, int numWords, const char *word) {
    for (int i = 0; i < numWords; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            return i; // Word found, return its index
        }
    }
    return -1; // Word not found
}

void process_text(FILE *file, WordCount *wordCounts, int *numWords) {
    char buffer[MAX_WORD_LENGTH];
    while (fscanf(file, "%49s", buffer) == 1) {
        to_lowercase(buffer); // Convert to lowercase for uniform comparison
        int index = find_word(wordCounts, *numWords, buffer);
        
        if (index != -1) {
            wordCounts[index].count++; // Increment count if word exists
        } else {
            // New word - add it to the list
            strcpy(wordCounts[*numWords].word, buffer);
            wordCounts[*numWords].count = 1;
            (*numWords)++;
        }
    }
}

void print_word_counts(WordCount *wordCounts, int numWords) {
    printf("\nWord Frequency Count:\n");
    printf("----------------------\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    printf("Welcome to the Word Frequency Counter!\n");
    printf("---------------------------------------\n");
    printf("Please enter the text (Ctrl+D to finish input):\n");

    // Read from standard input
    process_text(stdin, wordCounts, &numWords);
    
    // Print out the results
    print_word_counts(wordCounts, numWords);

    return 0;
}