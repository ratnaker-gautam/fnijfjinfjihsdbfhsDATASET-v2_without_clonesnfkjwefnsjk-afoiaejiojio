//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 200

// Structure to hold words and their frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Function declarations
void cleanText(char *text);
void splitIntoWords(char *text, char words[][MAX_WORD_LENGTH], int *wordCount);
void countWordFrequency(char words[][MAX_WORD_LENGTH], int wordCount, WordFrequency *freqList, int *freqCount);
void sortFrequencies(WordFrequency *freqList, int freqCount);
void displaySummary(WordFrequency *freqList, int freqCount);
void summarizeText(char *text);

int main() {
    char text[MAX_TEXT_LENGTH];

    printf("Enter the text to summarize (max %d characters):\n", MAX_TEXT_LENGTH);
    fgets(text, MAX_TEXT_LENGTH, stdin);
    
    summarizeText(text);

    return 0;
}

// Function to clean the text input
void cleanText(char *text) {
    char *src = text, *dest = text;
    while (*src) {
        if (*src != '.' && *src != ',' && *src != '?' && *src != '!' && *src != '\n') {
            *dest++ = *src;
        }
        src++;
    }
    *dest = '\0';  // Null-terminate cleaned string
}

// Function to split text into words
void splitIntoWords(char *text, char words[][MAX_WORD_LENGTH], int *wordCount) {
    char *token = strtok(text, " ");
    *wordCount = 0;
    while (token != NULL && *wordCount < MAX_WORDS) {
        strcpy(words[*wordCount], token);
        (*wordCount)++;
        token = strtok(NULL, " ");
    }
}

// Function to count frequency of each word
void countWordFrequency(char words[][MAX_WORD_LENGTH], int wordCount, WordFrequency *freqList, int *freqCount) {
    *freqCount = 0;
    for (int i = 0; i < wordCount; i++) {
        int found = 0;
        for (int j = 0; j < *freqCount; j++) {
            if (strcmp(words[i], freqList[j].word) == 0) {
                freqList[j].frequency++;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(freqList[*freqCount].word, words[i]);
            freqList[*freqCount].frequency = 1;
            (*freqCount)++;
        }
    }
}

// Function to sort the frequency list in descending order
void sortFrequencies(WordFrequency *freqList, int freqCount) {
    for (int i = 0; i < freqCount - 1; i++) {
        for (int j = i + 1; j < freqCount; j++) {
            if (freqList[i].frequency < freqList[j].frequency) {
                WordFrequency temp = freqList[i];
                freqList[i] = freqList[j];
                freqList[j] = temp;
            }
        }
    }
}

// Function to display the summarized text
void displaySummary(WordFrequency *freqList, int freqCount) {
    printf("\nText Summary:\n");
    for (int i = 0; i < freqCount && i < 10; i++) {
        printf("%s: %d\n", freqList[i].word, freqList[i].frequency);
    }
}

// Function to summarize the text
void summarizeText(char *text) {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    WordFrequency freqList[MAX_WORDS];
    int wordCount = 0, freqCount = 0;

    cleanText(text);
    splitIntoWords(text, words, &wordCount);
    countWordFrequency(words, wordCount, freqList, &freqCount);
    sortFrequencies(freqList, freqCount);
    displaySummary(freqList, freqCount);
}