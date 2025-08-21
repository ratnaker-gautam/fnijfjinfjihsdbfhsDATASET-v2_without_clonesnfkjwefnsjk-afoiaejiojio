//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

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

bool add_word(WordCount wordCounts[], int *numWords, const char *newWord) {
    for (int i = 0; i < *numWords; i++) {
        if (strcmp(wordCounts[i].word, newWord) == 0) {
            wordCounts[i].count++;
            return false; // Word already exists
        }
    }
    
    if (*numWords < MAX_WORDS) {
        strcpy(wordCounts[*numWords].word, newWord);
        wordCounts[*numWords].count = 1;
        (*numWords)++;
        return true; // New word added
    }
    
    return false; // No space to add new word
}

void print_word_counts(const WordCount wordCounts[], int numWords) {
    printf("Word Frequency Count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    char word[MAX_WORD_LENGTH];
    
    while (fscanf(file, "%99s", word) == 1) {
        to_lowercase(word);
        if (add_word(wordCounts, &numWords, word)) {
            printf("Added new word: %s\n", word);
        } else {
            printf("Incremented count for word: %s\n", word);
        }
    }

    fclose(file);
    print_word_counts(wordCounts, numWords);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    process_file(argv[1]);

    return EXIT_SUCCESS;
}