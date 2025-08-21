//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define WORD_LENGTH_MAX 100
#define NUM_WORDS_MAX 10000

typedef struct {
    char word[WORD_LENGTH_MAX];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char line[1000];
    char word[WORD_LENGTH_MAX];
    WordFrequency words[NUM_WORDS_MAX];
    int numWords = 0;

    // Open file for reading
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Read in words from file
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:\"'");
        while (token!= NULL) {
            // Convert word to lowercase and remove non-alphabetic characters
            strcpy(word, token);
            int i = 0;
            while (i < strlen(word)) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
                i++;
            }

            // Check if word is already in array
            bool found = false;
            for (int j = 0; j < numWords; j++) {
                if (strcmp(words[j].word, word) == 0) {
                    words[j].frequency++;
                    found = true;
                    break;
                }
            }

            // Add word to array if not already present
            if (!found) {
                strcpy(words[numWords].word, word);
                words[numWords].frequency = 1;
                numWords++;
            }

            if (numWords == NUM_WORDS_MAX) {
                printf("Maximum number of words reached.\n");
                exit(1);
            }

            token = strtok(NULL, ",.?!;:\"'");
        }
    }

    // Sort words by frequency
    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    // Print word frequencies
    printf("Word frequencies:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    // Close file
    fclose(file);

    return 0;
}