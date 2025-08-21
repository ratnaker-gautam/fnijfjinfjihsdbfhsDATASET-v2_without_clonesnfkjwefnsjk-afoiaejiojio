//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_WORDS 200
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFreq;

void toLowerCase(char *str) {
    for(int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void sanitizeInput(char *input) {
    char *p = input;
    while(*p) {
        if((*p >= 'A' && *p <= 'Z') || (*p >= 'a' && *p <= 'z') || *p == ' ' || *p == '\n') {
            p++;
        } else {
            *p = ' ';
        }
    }
}

void splitIntoWords(char *text, char words[MAX_WORDS][MAX_WORD_LENGTH], int *wordCount) {
    char *token = strtok(text, " ");
    *wordCount = 0;

    while(token != NULL) {
        strcpy(words[*wordCount], token);
        (*wordCount)++;
        token = strtok(NULL, " ");
    }
}

void calculateFrequencies(char words[MAX_WORDS][MAX_WORD_LENGTH], int wordCount, WordFreq wordFreq[MAX_WORDS], int *uniqueCount) {
    for(int i = 0; i < wordCount; i++) {
        int found = 0;
        for(int j = 0; j < *uniqueCount; j++) {
            if(strcmp(wordFreq[j].word, words[i]) == 0) {
                found = 1;
                wordFreq[j].frequency++;
                break;
            }
        }
        if(!found) {
            strcpy(wordFreq[*uniqueCount].word, words[i]);
            wordFreq[*uniqueCount].frequency = 1;
            (*uniqueCount)++;
        }
    }
}

int compare(const void *a, const void *b) {
    WordFreq *wordFreqA = (WordFreq *)a;
    WordFreq *wordFreqB = (WordFreq *)b;
    return (wordFreqB->frequency - wordFreqA->frequency);
}

void summarizeText(WordFreq wordFreq[MAX_WORDS], int uniqueCount) {
    if(uniqueCount > 0) {
        printf("\nWord Frequency Summary:\n");
        printf("-----------------------------------------------------\n");
        printf("| %-20s | Frequency                     |\n", "Word");
        printf("-----------------------------------------------------\n");
      
        for(int i = 0; i < uniqueCount; i++) {
            printf("| %-20s | %-29d |\n", wordFreq[i].word, wordFreq[i].frequency);
        }
        printf("-----------------------------------------------------\n");
    } else {
        printf("\nNo words found in the text.\n");
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    WordFreq wordFreq[MAX_WORDS];
    int wordCount = 0, uniqueCount = 0;

    printf("Enter text (end with Ctrl-D):\n");
    // Read input until EOF
    while(fgets(text, sizeof(text), stdin) != NULL) {
        sanitizeInput(text);
        toLowerCase(text);
        splitIntoWords(text, words, &wordCount);
    }

    calculateFrequencies(words, wordCount, wordFreq, &uniqueCount);

    // Sort the frequencies
    qsort(wordFreq, uniqueCount, sizeof(WordFreq), compare);

    summarizeText(wordFreq, uniqueCount);

    return 0;
}