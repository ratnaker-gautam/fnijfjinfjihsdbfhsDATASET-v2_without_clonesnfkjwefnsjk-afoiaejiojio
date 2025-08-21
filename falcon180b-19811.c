//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = a;
    const WordFrequency *wordB = b;
    
    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);
    
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    char *token;
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;
    
    printf("Enter text to analyze: ");
    fgets(input, MAX_WORD_LENGTH, stdin);
    
    // Remove leading/trailing whitespace
    input[strcspn(input, "\n")] = '\0';
    
    // Convert input to lowercase
    for (int i = 0; input[i]!= '\0'; i++) {
        input[i] = tolower(input[i]);
    }
    
    // Tokenize input
    token = strtok(input, ",.-?!;:");
    while (token!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Too many words.\n");
            return 1;
        }
        
        strcpy(wordFrequencies[numWords].word, token);
        wordFrequencies[numWords].count = 1;
        numWords++;
        
        token = strtok(NULL, ",.-?!;:");
    }
    
    // Print word frequencies
    printWordFrequencies(wordFrequencies, numWords);
    
    return 0;
}