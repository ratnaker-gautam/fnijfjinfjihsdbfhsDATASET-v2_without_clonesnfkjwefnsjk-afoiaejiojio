//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_WORDS 5000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

typedef struct {
    int numWords;
    WordFrequency *wordFrequencies;
} TextAnalysis;

void readTextFile(char *filename, TextAnalysis *analysis) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }

    analysis->numWords = 0;
    analysis->wordFrequencies = (WordFrequency *) malloc(MAX_WORDS * sizeof(WordFrequency));
    memset(analysis->wordFrequencies, 0, MAX_WORDS * sizeof(WordFrequency));

    char word[MAX_WORD_LENGTH];
    int wordLength = 0;
    while (fscanf(file, "%s", word)!= EOF) {
        int i;
        for (i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
                break;
            }
        }
        wordLength = strlen(word);
        if (wordLength > MAX_WORD_LENGTH) {
            wordLength = MAX_WORD_LENGTH;
        }
        strncpy(analysis->wordFrequencies[analysis->numWords].word, word, wordLength);
        analysis->wordFrequencies[analysis->numWords].count++;
        analysis->numWords++;
    }

    fclose(file);
}

void printWordFrequencies(TextAnalysis *analysis) {
    printf("Word frequencies:\n");
    for (int i = 0; i < analysis->numWords; i++) {
        printf("%s: %d\n", analysis->wordFrequencies[i].word, analysis->wordFrequencies[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    TextAnalysis analysis;
    readTextFile(argv[1], &analysis);
    printWordFrequencies(&analysis);

    return 0;
}