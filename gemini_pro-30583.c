//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct _WordFrequency {
    char word[MAX_WORD_LEN];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *w1 = (WordFrequency *)a;
    WordFrequency *w2 = (WordFrequency *)b;
    return strcmp(w1->word, w2->word);
}

int main() {
    char *text = "This is a sample text to demonstrate word frequency counting. This text contains multiple occurrences of common words like 'This', 'is', 'a', 'the', 'of', 'and' and less common words like 'demonstrate', 'word', 'frequency', 'counting', 'contains', 'occurrences', 'common', 'text'.";
    char *words[MAX_WORDS];
    int wordCount = 0;

    // Tokenize the text into words
    char *token = strtok(text, " ");
    while (token != NULL) {
        words[wordCount++] = token;
        token = strtok(NULL, " ");
    }

    // Create an array of word frequencies
    WordFrequency wordFrequencies[MAX_WORDS];
    memset(wordFrequencies, 0, sizeof(wordFrequencies));

    // Count the frequency of each word
    for (int i = 0; i < wordCount; i++) {
        int found = 0;
        for (int j = 0; j < MAX_WORDS; j++) {
            if (strcmp(words[i], wordFrequencies[j].word) == 0) {
                wordFrequencies[j].frequency++;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(wordFrequencies[MAX_WORDS - 1].word, words[i]);
            wordFrequencies[MAX_WORDS - 1].frequency = 1;
        }
    }

    // Sort the word frequencies in ascending order of word
    qsort(wordFrequencies, MAX_WORDS, sizeof(WordFrequency), compareWords);

    // Print the word frequencies
    printf("Word Frequency Table:\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordFrequencies[i].frequency > 0) {
            printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
        }
    }

    return 0;
}