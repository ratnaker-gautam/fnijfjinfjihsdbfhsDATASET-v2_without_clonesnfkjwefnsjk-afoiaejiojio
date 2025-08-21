//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 10000
#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 500
#define MAX_WORD_COUNT 1000

// Structure to store word frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFreq;

// Function prototypes
void toLowerCase(char *str);
void extractWords(char *text, WordFreq wordFreqs[], int *wordCount);
void summarizeText(char *text, WordFreq wordFreqs[], int wordCount);
void removePunctuation(char *str);
int compare(const void *a, const void *b);

int main() {
    char text[MAX_TEXT_LENGTH];

    printf("Enter the text to summarize (max %d characters):\n", MAX_TEXT_LENGTH);
    fgets(text, sizeof(text), stdin);

    WordFreq wordFreqs[MAX_WORD_COUNT];
    int wordCount = 0;

    extractWords(text, wordFreqs, &wordCount);
    summarizeText(text, wordFreqs, wordCount);

    return 0;
}

// Function to convert a string to lower case
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to extract words from the text and calculate frequency
void extractWords(char *text, WordFreq wordFreqs[], int *wordCount) {
    char *token;
    char delim[] = " \n";
    char tempText[MAX_TEXT_LENGTH];
    
    strncpy(tempText, text, MAX_TEXT_LENGTH);
    removePunctuation(tempText);
    toLowerCase(tempText);

    token = strtok(tempText, delim);
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < *wordCount; i++) {
            if (strcmp(wordFreqs[i].word, token) == 0) {
                wordFreqs[i].count++;
                found = 1;
                break;
            }
        }
        if (!found && *wordCount < MAX_WORD_COUNT) {
            strcpy(wordFreqs[*wordCount].word, token);
            wordFreqs[*wordCount].count = 1;
            (*wordCount)++;
        }
        token = strtok(NULL, delim);
    }
}

// Function to summarize the text based on word frequency
void summarizeText(char *text, WordFreq wordFreqs[], int wordCount) {
    printf("\nSummary of the text:\n");

    // Sort the word frequencies in descending order
    qsort(wordFreqs, wordCount, sizeof(WordFreq), compare);

    // Print most frequent words
    for (int i = 0; i < (wordCount < 10 ? wordCount : 10); i++) {
        printf("%s: %d\n", wordFreqs[i].word, wordFreqs[i].count);
    }
}

// Function to compare two WordFreq structures for qsort
int compare(const void *a, const void *b) {
    WordFreq *wordFreqA = (WordFreq *)a;
    WordFreq *wordFreqB = (WordFreq *)b;
    return wordFreqB->count - wordFreqA->count; // Descending order
}

// Function to remove punctuation from a string
void removePunctuation(char *str) {
    char cleanStr[MAX_TEXT_LENGTH];
    int j = 0;
    for (int i = 0; str[i]; i++) {
        if (isalnum(str[i]) || isspace(str[i])) {
            cleanStr[j++] = str[i];
        }
    }
    cleanStr[j] = '\0';
    strcpy(str, cleanStr);
}