//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 10000
#define MAX_SENTENCES 100
#define MAX_SENTENCE_LENGTH 500
#define MAX_WORDS 200
#define MAX_WORD_LENGTH 100

typedef struct {
    char* word;
    int frequency;
} WordFrequency;

void toLowerCase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int isAlphaNum(char c) {
    return isalnum(c) || (c == '\'') || (c == '-');
}

void tokenizeText(char* text, char sentences[MAX_SENTENCES][MAX_SENTENCE_LENGTH], int* sentenceCount) {
    char* sentence = strtok(text, ".");
    while (sentence != NULL) {
        strncpy(sentences[*sentenceCount], sentence, MAX_SENTENCE_LENGTH);
        sentences[*sentenceCount][MAX_SENTENCE_LENGTH - 1] = '\0'; // ensure null termination
        (*sentenceCount)++;
        sentence = strtok(NULL, ".");
    }
}

void calculateWordFrequency(char* text, WordFrequency words[MAX_WORDS], int* wordCount) {
    char* token = strtok(text, " ,;:\n\t");
    while (token != NULL) {
        toLowerCase(token);
        int found = 0;
        for (int i = 0; i < *wordCount; i++) {
            if (strcmp(words[i].word, token) == 0) {
                words[i].frequency++;
                found = 1;
                break;
            }
        }
        if (!found && *wordCount < MAX_WORDS) {
            words[*wordCount].word = strdup(token);
            words[*wordCount].frequency = 1;
            (*wordCount)++;
        }
        token = strtok(NULL, " ,;:\n\t");
    }
}

int compare(const void* a, const void* b) {
    return ((WordFrequency*)b)->frequency - ((WordFrequency*)a)->frequency;
}

void summarizeText(char sentences[MAX_SENTENCES][MAX_SENTENCE_LENGTH], int sentenceCount, WordFrequency words[MAX_WORDS], int wordCount) {
    int selected[MAX_SENTENCES] = {0}; // to track selected sentences
    int selectCount = 0;

    for (int i = 0; i < wordCount; i++) {
        for (int j = 0; j < sentenceCount; j++) {
            if (strstr(sentences[j], words[i].word) && !selected[j]) {
                selected[j] = 1;
                selectCount++;
                break; // select only the first found sentence that contains the word
            }
        }
    }

    printf("\nSummary:\n");
    for (int j = 0; j < sentenceCount; j++) {
        if (selected[j]) {
            printf("%s.\n", sentences[j]);
        }
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];
    char sentences[MAX_SENTENCES][MAX_SENTENCE_LENGTH];
    WordFrequency words[MAX_WORDS];
    int sentenceCount = 0;
    int wordCount = 0;

    printf("Enter the text to be summarized (end with EOF):\n");
    fread(text, sizeof(char), MAX_TEXT_LENGTH, stdin);
    
    // Tokenize into sentences
    tokenizeText(text, sentences, &sentenceCount);
    
    // Calculate word frequency
    strcpy(text, ""); // Re-preparing the text for word frequency analysis
    fread(text, sizeof(char), MAX_TEXT_LENGTH, stdin);
    calculateWordFrequency(text, words, &wordCount);
    
    // Sort words by frequency
    qsort(words, wordCount, sizeof(WordFrequency), compare);
    
    // Summarize the text
    summarizeText(sentences, sentenceCount, words, wordCount);

    // Free allocated memory
    for (int i = 0; i < wordCount; i++) {
        free(words[i].word);
    }

    return 0;
}