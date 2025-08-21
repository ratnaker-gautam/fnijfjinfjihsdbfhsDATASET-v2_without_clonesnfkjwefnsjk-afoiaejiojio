//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MIN_WORD_LEN 3
#define MAX_WORD_LEN 30

typedef struct {
    char word[MAX_WORD_LEN+1];
    int frequency;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    const WordFrequency* wf1 = (const WordFrequency*)a;
    const WordFrequency* wf2 = (const WordFrequency*)b;
    return strcmp(wf1->word, wf2->word);
}

int main() {
    // Initialize word frequency table
    WordFrequency* wordFrequencyTable = (WordFrequency*)malloc(MAX_WORDS * sizeof(WordFrequency));
    memset(wordFrequencyTable, 0, MAX_WORDS * sizeof(WordFrequency));

    // Read input text file
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    // Process input text
    char line[1024];
    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        // Tokenize line into words
        char* token = strtok(line, " \t\r\n\f\v.,!?;:\"'");
        while (token!= NULL) {
            // Convert word to lowercase and update frequency table
            char word[MAX_WORD_LEN+1];
            int len = strlen(token);
            if (len >= MIN_WORD_LEN && len <= MAX_WORD_LEN) {
                strcpy(word, token);
                for (int i = 0; i < len; i++) {
                    word[i] = tolower(word[i]);
                }
                WordFrequency* wf = (WordFrequency*)bsearch(word, wordFrequencyTable, MAX_WORDS, sizeof(WordFrequency), compareWords);
                if (wf == NULL) {
                    wf = (WordFrequency*)malloc(sizeof(WordFrequency));
                    strcpy(wf->word, word);
                    wf->frequency = 1;
                    wordFrequencyTable[MAX_WORDS - 1] = *wf;
                    qsort(wordFrequencyTable, MAX_WORDS, sizeof(WordFrequency), compareWords);
                } else {
                    wf->frequency++;
                }
            }
            token = strtok(NULL, " \t\r\n\f\v.,!?;:\"'");
        }
    }

    // Close input file
    fclose(inputFile);

    // Sort word frequency table by frequency
    qsort(wordFrequencyTable, MAX_WORDS, sizeof(WordFrequency), compareWords);

    // Print word frequency table
    printf("Word\tFrequency\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordFrequencyTable[i].frequency > 0) {
            printf("%s\t%d\n", wordFrequencyTable[i].word, wordFrequencyTable[i].frequency);
        }
    }

    // Free memory
    for (int i = 0; i < MAX_WORDS; i++) {
        free(wordFrequencyTable[i].word);
    }
    free(wordFrequencyTable);

    return 0;
}