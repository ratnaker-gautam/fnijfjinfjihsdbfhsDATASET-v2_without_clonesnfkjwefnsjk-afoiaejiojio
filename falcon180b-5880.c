//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 10000
#define WORD_SIZE 20

typedef struct {
    char word[WORD_SIZE];
    int frequency;
} WordFrequency;

void addWord(WordFrequency *wordFrequencyArray, int currentSize, char *word) {
    int i;
    for (i = 0; i < currentSize; i++) {
        if (strcmp(wordFrequencyArray[i].word, word) == 0) {
            wordFrequencyArray[i].frequency++;
            return;
        }
    }
    strcpy(wordFrequencyArray[currentSize].word, word);
    wordFrequencyArray[currentSize].frequency = 1;
    currentSize++;
}

void printWordFrequency(WordFrequency *wordFrequencyArray, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%s: %d\n", wordFrequencyArray[i].word, wordFrequencyArray[i].frequency);
    }
}

int main() {
    FILE *file;
    char ch;
    char word[WORD_SIZE];
    int insideWord = 0;
    WordFrequency wordFrequencyArray[MAX_WORDS];
    int currentSize = 0;

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            insideWord = 1;
            word[0] = toupper(ch);
            strcat(word, "");
        } else if (insideWord) {
            insideWord = 0;
            addWord(wordFrequencyArray, currentSize, word);
        }
    }

    if (insideWord) {
        insideWord = 0;
        addWord(wordFrequencyArray, currentSize, word);
    }

    fclose(file);

    printWordFrequency(wordFrequencyArray, currentSize);

    return 0;
}