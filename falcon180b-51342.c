//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void readFile(FILE *file, WordFrequency *wordFrequencies) {
    char ch;
    int i = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            wordFrequencies[i].word[wordFrequencies[i].frequency] = tolower(ch);
            wordFrequencies[i].frequency++;
        } else {
            wordFrequencies[i].word[wordFrequencies[i].frequency] = '\0';
            i++;
        }
    }
}

void countWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    int i, j;
    for (i = 0; i < numWords - 1; i++) {
        for (j = i + 1; j < numWords; j++) {
            if (strcmp(wordFrequencies[i].word, wordFrequencies[j].word) == 0) {
                wordFrequencies[i].frequency += wordFrequencies[j].frequency;
                wordFrequencies[j] = wordFrequencies[numWords - 1];
                numWords--;
                j--;
            }
        }
    }
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    FILE *file;
    char filename[100];
    printf("Enter the name of the file to read: ");
    scanf("%s", filename);
    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;
    readFile(file, wordFrequencies);
    fclose(file);
    countWordFrequencies(wordFrequencies, numWords);
    printWordFrequencies(wordFrequencies, numWords);
    return 0;
}