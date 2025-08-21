//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

WordFrequency wordFreqList[MAX_WORDS];
int totalWords = 0;

void addWord(const char *word) {
    for (int i = 0; i < totalWords; i++) {
        if (strcmp(wordFreqList[i].word, word) == 0) {
            wordFreqList[i].frequency++;
            return;
        }
    }

    // Add new word if not found
    strncpy(wordFreqList[totalWords].word, word, MAX_WORD_LENGTH);
    wordFreqList[totalWords].frequency = 1;
    totalWords++;
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int compareFrequency(const void *a, const void *b) {
    return ((WordFrequency *)b)->frequency - ((WordFrequency *)a)->frequency;
}

void summarizeText(FILE *file) {
    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%49s", word) == 1) {
        // Remove punctuation and convert to lower case
        char cleanWord[MAX_WORD_LENGTH];
        int j = 0;
        for (int i = 0; word[i]; i++) {
            if (isalpha(word[i])) {
                cleanWord[j++] = word[i];
            }
        }
        cleanWord[j] = '\0';
        toLowerCase(cleanWord);
        
        if (strlen(cleanWord) > 0) {
            addWord(cleanWord);
        }
    }

    qsort(wordFreqList, totalWords, sizeof(WordFrequency), compareFrequency);

    printf("Summary of the text based on word frequency: \n");
    for (int i = 0; i < totalWords && i < 10; i++) {
        printf("%s: %d\n", wordFreqList[i].word, wordFreqList[i].frequency);
    }
}

int main() {
    char filename[100];
    printf("Enter the filename to summarize: ");
    scanf("%99s", filename);

    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    summarizeText(file);
    
    fclose(file);
    return EXIT_SUCCESS;
}