//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    WordCount *wordCountA = (WordCount *) a;
    WordCount *wordCountB = (WordCount *) b;
    return strcmp(wordCountA->word, wordCountB->word);
}

void countWords(char *text) {
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    int wordLength;
    char *currentChar;
    WordCount wordCounts[MAX_WORD_COUNT];

    // Initialize all word counts to zero
    for (int i = 0; i < MAX_WORD_COUNT; i++) {
        wordCounts[i].count = 0;
    }

    // Loop through the text and count the frequency of each word
    currentChar = text;
    while (*currentChar!= '\0') {
        if (isalpha(*currentChar)) {
            // Start of a new word
            word[0] = tolower(*currentChar);
            wordLength = 1;
            currentChar++;
            while (isalpha(*currentChar)) {
                // Append the current character to the word
                word[wordLength++] = tolower(*currentChar);
                currentChar++;
            }
            word[wordLength] = '\0';

            // Update the word count for the current word
            for (int i = 0; i < MAX_WORD_COUNT; i++) {
                if (strcmp(word, wordCounts[i].word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }
        } else {
            // Non-alphabetic character, skip it
            currentChar++;
        }
    }

    // Sort the word counts by word
    qsort(wordCounts, MAX_WORD_COUNT, sizeof(WordCount), compare);

    // Print the word counts
    for (int i = 0; i < MAX_WORD_COUNT && wordCounts[i].count > 0; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    char text[] = "The quick brown fox jumps over the lazy dog. "
                   "The quick brown fox jumps over the lazy dog. "
                   "The quick brown fox jumps over the lazy dog. "
                   "The quick brown fox jumps over the lazy dog. "
                   "The quick brown fox jumps over the lazy dog. ";
    countWords(text);
    return 0;
}