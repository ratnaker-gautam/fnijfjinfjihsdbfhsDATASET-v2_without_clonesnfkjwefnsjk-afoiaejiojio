//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compare(const void *a, const void *b) {
    WordFrequency *wordFreqA = (WordFrequency *)a;
    WordFrequency *wordFreqB = (WordFrequency *)b;
    return strcmp(wordFreqA->word, wordFreqB->word);
}

int add_word(WordFrequency *wordList, int wordCount, const char *word) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(wordList[i].word, word) == 0) {
            wordList[i].frequency++;
            return wordCount;  // No new word added
        }
    }
    // Add new word
    strcpy(wordList[wordCount].word, word);
    wordList[wordCount].frequency = 1;
    return wordCount + 1;  // New word added
}

void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s for reading.\n", filename);
        exit(EXIT_FAILURE);
    }

    WordFrequency wordList[MAX_WORDS];
    int wordCount = 0;
    char word[MAX_WORD_LENGTH];

    // Read words from the file
    while (fscanf(file, "%99s", word) == 1) {
        // Normalize the word: convert to lowercase and remove punctuation
        for (int i = 0; word[i]; i++) {
            word[i] = tolower(word[i]);  // Convert to lowercase
            if (ispunct(word[i])) {  // Remove punctuation
                for (int j = i; j < strlen(word) - 1; j++) {
                    word[j] = word[j + 1];
                }
                word[strlen(word) - 1] = '\0';
                i--;  // Check the current position again
            }
        }
        wordCount = add_word(wordList, wordCount, word);
    }

    fclose(file);

    // Sort the words alphabetically
    qsort(wordList, wordCount, sizeof(WordFrequency), compare);

    // Display the word frequencies
    printf("Word Frequency Count:\n");
    printf("---------------------\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    process_file(argv[1]);
    return EXIT_SUCCESS;
}