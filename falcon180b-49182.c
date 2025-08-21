//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *inputFile;
    char inputBuffer[1024];
    char *token;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(inputBuffer, sizeof(inputBuffer), inputFile)!= NULL) {
        // Remove newline character
        inputBuffer[strcspn(inputBuffer, "\n")] = '\0';

        // Convert all characters to lowercase
        for (int i = 0; inputBuffer[i]!= '\0'; i++) {
            inputBuffer[i] = tolower(inputBuffer[i]);
        }

        // Tokenize input buffer
        token = strtok(inputBuffer, ",.!?;:\"'");

        while (token!= NULL) {
            // Check if word is already in array
            WordCount *existingWord = bsearch(token, words, numWords, sizeof(WordCount), compareWords);

            if (existingWord == NULL) {
                // Word not found, add to array
                if (numWords >= MAX_WORDS) {
                    printf("Error: maximum number of words reached.\n");
                    fclose(inputFile);
                    return 1;
                }

                strncpy(existingWord->word, token, MAX_WORD_LENGTH);
                existingWord->count = 1;
                numWords++;
            } else {
                // Word found, increment count
                existingWord->count++;
            }

            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(inputFile);

    // Sort words by frequency
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print word counts
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}