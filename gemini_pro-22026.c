//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char* word;
    int count;
} WordFrequency;

int compareWordFrequency(const void* a, const void* b) {
    WordFrequency* wf1 = (WordFrequency*)a;
    WordFrequency* wf2 = (WordFrequency*)b;
    return strcmp(wf1->word, wf2->word);
}

int main() {
    char* inputText = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Maecenas eget lacus eget nunc tincidunt laoreet. Vivamus eget libero eget nunc tincidunt laoreet. Maecenas eget lacus eget nunc tincidunt laoreet. Vivamus eget libero eget nunc tincidunt laoreet. Maecenas eget lacus eget nunc tincidunt laoreet. Vivamus eget libero eget nunc tincidunt laoreet. Maecenas eget lacus eget nunc tincidunt laoreet. Vivamus eget libero eget nunc tincidunt laoreet.";

    char* token = strtok(inputText, " ,.");
    WordFrequency* wordFrequencies = malloc(sizeof(WordFrequency));
    int wordCount = 0;
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < wordCount; i++) {
            if (strcmp(token, wordFrequencies[i].word) == 0) {
                wordFrequencies[i].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            wordFrequencies = realloc(wordFrequencies, sizeof(WordFrequency) * (wordCount + 1));
            wordFrequencies[wordCount].word = malloc(strlen(token) + 1);
            strcpy(wordFrequencies[wordCount].word, token);
            wordFrequencies[wordCount].count = 1;
            wordCount++;
        }
        token = strtok(NULL, " ,.");
    }

    qsort(wordFrequencies, wordCount, sizeof(WordFrequency), compareWordFrequency);

    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }

    for (int i = 0; i < wordCount; i++) {
        free(wordFrequencies[i].word);
    }
    free(wordFrequencies);

    return 0;
}