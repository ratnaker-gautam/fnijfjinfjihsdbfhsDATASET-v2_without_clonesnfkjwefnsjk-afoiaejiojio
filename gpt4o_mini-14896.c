//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void clearWordFrequency(WordFrequency *wf) {
    strcpy(wf->word, "");
    wf->count = 0;
}

int isEndOfWord(char c) {
    return !isalpha(c);
}

int findWordFrequency(WordFrequency *wfArray, int index, const char *word) {
    for (int i = 0; i < index; i++) {
        if (strcmp(wfArray[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void addWordFrequency(WordFrequency *wfArray, int *index, const char *word) {
    int wordIndex = findWordFrequency(wfArray, *index, word);
    if (wordIndex != -1) {
        wfArray[wordIndex].count++;
    } else {
        strcpy(wfArray[*index].word, word);
        wfArray[*index].count = 1;
        (*index)++;
    }
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void sortWordFrequencies(WordFrequency *wfArray, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (wfArray[j].count < wfArray[j + 1].count) {
                WordFrequency temp = wfArray[j];
                wfArray[j] = wfArray[j + 1];
                wfArray[j + 1] = temp;
            }
        }
    }
}

void printTopWords(WordFrequency *wfArray, int size, int topN) {
    printf("Top %d word frequencies:\n", topN);
    for (int i = 0; i < topN && i < size; i++) {
        if (wfArray[i].count > 0) {
            printf("%s: %d\n", wfArray[i].word, wfArray[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    WordFrequency wfArray[MAX_WORDS];
    int index = 0;
    char word[MAX_WORD_LENGTH];
    int charIndex = 0;

    while (1) {
        char c = fgetc(file);
        if (feof(file)) break;

        if (isEndOfWord(c)) {
            if (charIndex > 0) {
                word[charIndex] = '\0';
                toLowerCase(word);
                addWordFrequency(wfArray, &index, word);
                charIndex = 0;
            }
        } else {
            if (charIndex < MAX_WORD_LENGTH - 1) {
                word[charIndex++] = c;
            }
        }
    }

    // Handle the last word if there is one
    if (charIndex > 0) {
        word[charIndex] = '\0';
        toLowerCase(word);
        addWordFrequency(wfArray, &index, word);
    }

    fclose(file);

    sortWordFrequencies(wfArray, index);

    if (index > 0) {
        printTopWords(wfArray, index, 10); // Print top 10 frequent words
    } else {
        printf("No words found in the file.\n");
    }

    return 0;
}