//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = (const WordFrequency*) a;
    const WordFrequency* wordB = (const WordFrequency*) b;
    return strcmp(wordA->word, wordB->word);
}

void countWords(char* text, WordFrequency* wordFrequencies) {
    char* word = strtok(text, ",.!?;:\"'()[]{}<>");
    while (word!= NULL) {
        int i;
        for (i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }
        WordFrequency* match = bsearch(word, wordFrequencies, MAX_WORDS, sizeof(WordFrequency), compareWords);
        if (match == NULL) {
            if (wordFrequencies->frequency >= MAX_WORDS) {
                printf("Error: Maximum number of words exceeded.\n");
                exit(1);
            }
            strncpy(wordFrequencies->word, word, MAX_WORD_LENGTH);
            wordFrequencies->frequency = 1;
            wordFrequencies++;
        } else {
            match->frequency++;
        }
        word = strtok(NULL, ",.!?;:\"'()[]{}<>");
    }
}

void printWordFrequencies(WordFrequency* wordFrequencies, int numWords) {
    printf("Word frequencies:\n");
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    char text[1000000];
    printf("Enter text:\n");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0'; // Remove newline character
    
    WordFrequency wordFrequencies[MAX_WORDS];
    countWords(text, wordFrequencies);
    
    int numWords = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordFrequencies[i].frequency > 0) {
            numWords++;
        }
    }
    
    printWordFrequencies(wordFrequencies, numWords);
    
    return 0;
}