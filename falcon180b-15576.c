//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

// Structure to store word frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Function to compare two words (case insensitive)
int compareWords(const void *a, const void *b) {
    const char *word1 = *(const char **)a;
    const char *word2 = *(const char **)b;
    return strcasecmp(word1, word2);
}

// Function to count word frequency
void countWords(char *text, WordFrequency *wordFrequencies) {
    char *word = strtok(text, ",.?!;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (wordFrequencies[i].word[0] == '\0') {
                strncpy(wordFrequencies[i].word, word, MAX_WORD_LENGTH - 1);
                wordFrequencies[i].word[MAX_WORD_LENGTH - 1] = '\0';
                wordFrequencies[i].frequency++;
                break;
            } else if (strcmp(wordFrequencies[i].word, word) == 0) {
                wordFrequencies[i].frequency++;
                break;
            }
        }
        if (i == MAX_WORDS) {
            printf("Warning: Maximum number of words reached.\n");
        }
        word = strtok(NULL, ",.?!;:");
    }
}

// Function to sort words by frequency
void sortWords(WordFrequency *wordFrequencies) {
    qsort(wordFrequencies, MAX_WORDS, sizeof(WordFrequency), compareWords);
}

// Function to print word frequency
void printWords(WordFrequency *wordFrequencies) {
    printf("Word\tFrequency\n");
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (wordFrequencies[i].word[0]!= '\0') {
            printf("%s\t%d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
        }
    }
}

int main() {
    char text[100000];
    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0'; // Remove newline character

    WordFrequency wordFrequencies[MAX_WORDS];
    countWords(text, wordFrequencies);
    sortWords(wordFrequencies);
    printWords(wordFrequencies);

    return 0;
}