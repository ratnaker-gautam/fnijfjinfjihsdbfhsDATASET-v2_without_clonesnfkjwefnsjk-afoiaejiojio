//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    const Word *wa = (const Word *)a;
    const Word *wb = (const Word *)b;
    return strcmp(wa->word, wb->word);
}

int main() {
    // Read the input text
    char text[10000];
    printf("Enter the text to analyze:\n");
    fgets(text, 10000, stdin);

    // Tokenize the text into words
    char *words[MAX_WORDS];
    int numWords = 0;
    char *word = strtok(text, " ,.-!?");
    while (word != NULL && numWords < MAX_WORDS) {
        words[numWords++] = word;
        word = strtok(NULL, " ,.-!?");
    }

    // Count the frequency of each word
    Word wordCounts[MAX_WORDS];
    int numWordCounts = 0;
    for (int i = 0; i < numWords; i++) {
        int found = 0;
        for (int j = 0; j < numWordCounts; j++) {
            if (strcmp(words[i], wordCounts[j].word) == 0) {
                wordCounts[j].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(wordCounts[numWordCounts].word, words[i]);
            wordCounts[numWordCounts].count = 1;
            numWordCounts++;
        }
    }

    // Sort the word counts in descending order
    qsort(wordCounts, numWordCounts, sizeof(Word), compareWords);

    // Print the word counts
    printf("\nWord Frequency Table:\n");
    for (int i = 0; i < numWordCounts; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}