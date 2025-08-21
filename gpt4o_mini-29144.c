//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000
#define MAX_SENTENCES 100
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

// Structure to hold the frequency of words
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFreq;

// Global variables
WordFreq wordFreq[MAX_WORDS];
int wordCount = 0;

// Function prototypes
void processText(char *text);
void addWord(char *word);
int compare(const void *a, const void *b);
void summarizeText(char *text);
void extractSentences(char *text, char sentences[MAX_SENTENCES][MAX_LENGTH], int *sentenceCount);
void freeResources(char **sentences, int count);

int main() {
    char *inputText = (char *)malloc(MAX_LENGTH * sizeof(char));
    if (inputText == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    printf("Enter the text to summarize (max %d characters):\n", MAX_LENGTH);
    fgets(inputText, MAX_LENGTH, stdin);

    processText(inputText);
    summarizeText(inputText);
    
    free(inputText);
    return 0;
}

// Function to process the text and calculate word frequency
void processText(char *text) {
    char *word = strtok(text, " \n.,;:\"!?()");
    while (word != NULL) {
        // Clean up the word
        for (int i = 0; word[i]; i++) {
            word[i] = tolower(word[i]);
        }
        addWord(word);
        word = strtok(NULL, " \n.,;:\"!?()");
    }

    // Sort words by frequency
    qsort(wordFreq, wordCount, sizeof(WordFreq), compare);
}

// Function to add word to the frequency list
void addWord(char *word) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(wordFreq[i].word, word) == 0) {
            wordFreq[i].count++;
            return;
        }
    }
    // New word
    strcpy(wordFreq[wordCount].word, word);
    wordFreq[wordCount].count = 1;
    wordCount++;
}

// Comparison function for qsort
int compare(const void *a, const void *b) {
    return ((WordFreq *)b)->count - ((WordFreq *)a)->count;
}

// Function to summarize the text
void summarizeText(char *text) {
    char sentences[MAX_SENTENCES][MAX_LENGTH];
    int sentenceCount = 0;
    
    extractSentences(text, sentences, &sentenceCount);
    
    printf("\nSummary:\n");
    // Display the top 3 sentences based on frequency
    for (int i = 0; i < sentenceCount && i < 3; i++) {
        printf("%s\n", sentences[i]);
    }
}

// Function to extract sentences from the text
void extractSentences(char *text, char sentences[MAX_SENTENCES][MAX_LENGTH], int *sentenceCount) {
    char *sentence = strtok(text, ".");
    while (sentence != NULL) {
        strcpy(sentences[*sentenceCount], sentence);
        (*sentenceCount)++;
        sentence = strtok(NULL, ".");
    }
}

// Free allocated resources (if any)
void freeResources(char **sentences, int count) {
    for (int i = 0; i < count; i++) {
        free(sentences[i]);
    }
}