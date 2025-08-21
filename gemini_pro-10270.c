//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

// Structure to represent a word and its count
typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

// Function to compare two WordCount structures
int compareWordCount(const void *a, const void *b) {
    return strcmp(((WordCount *)a)->word, ((WordCount *)b)->word);
}

int main() {
    // Initialize an array of WordCount structures
    WordCount wordCounts[MAX_WORDS];

    // Initialize the word count of each word to 0
    for (int i = 0; i < MAX_WORDS; i++) {
        wordCounts[i].count = 0;
    }

    // Get the input text from the user
    char inputText[10000];
    printf("Enter the text: ");
    fgets(inputText, sizeof(inputText), stdin);

    // Tokenize the input text into words
    char *words[MAX_WORDS];
    int numWords = 0;
    char *word = strtok(inputText, " ");
    while (word != NULL) {
        words[numWords++] = word;
        word = strtok(NULL, " ");
    }

    // Count the number of occurrences of each word
    for (int i = 0; i < numWords; i++) {
        int found = 0;
        for (int j = 0; j < MAX_WORDS; j++) {
            if (strcmp(words[i], wordCounts[j].word) == 0) {
                wordCounts[j].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(wordCounts[MAX_WORDS - 1].word, words[i]);
            wordCounts[MAX_WORDS - 1].count = 1;
        }
    }

    // Sort the WordCount structures in alphabetical order
    qsort(wordCounts, MAX_WORDS, sizeof(WordCount), compareWordCount);

    // Print the word counts
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].count != 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }

    return 0;
}