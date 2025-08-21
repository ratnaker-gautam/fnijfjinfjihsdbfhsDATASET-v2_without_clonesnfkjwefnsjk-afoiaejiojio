//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int frequency;
} WordFrequency;

WordFrequency wordFrequencies[MAX_WORDS];
int wordCount = 0;

void addWord(char *word) {
    int i;
    for (i = 0; i < wordCount; i++) {
        if (strcmp(word, wordFrequencies[i].word) == 0) {
            wordFrequencies[i].frequency++;
            return;
        }
    }
    if (wordCount >= MAX_WORDS) {
        printf("Error: Maximum number of words (%d) reached.\n", MAX_WORDS);
        exit(1);
    }
    strcpy(wordFrequencies[wordCount].word, word);
    wordFrequencies[wordCount].frequency = 1;
    wordCount++;
}

void printWordFrequencies() {
    int i;
    for (i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    char input[MAX_WORD_LENGTH];
    char *word;
    int wordLength;
    
    printf("Enter text:\n");
    fgets(input, MAX_WORD_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';
    
    word = strtok(input, ",.?!;:\"'`[]{}()<>");
    while (word!= NULL) {
        wordLength = strlen(word);
        if (wordLength > 0 && isalpha(word[0])) {
            addWord(word);
        }
        word = strtok(NULL, ",.?!;:\"'`[]{}()<>");
    }
    
    printWordFrequencies();
    
    return 0;
}