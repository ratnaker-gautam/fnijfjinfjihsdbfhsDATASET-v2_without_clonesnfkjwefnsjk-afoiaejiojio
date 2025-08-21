//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

typedef struct {
    char word[20];
    int count;
} WordFrequency;

void readFile(FILE *file, char *buffer, int bufferSize) {
    int ch;
    int i = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (isspace(ch)) {
            buffer[i] = '\0';
            i = 0;
        } else {
            buffer[i++] = tolower(ch);
            if (i >= bufferSize - 2) {
                buffer[i] = '\0';
                break;
            }
        }
    }

    if (i > 0) {
        buffer[i] = '\0';
    }
}

void countWords(char *buffer, WordFrequency *frequencies, int numWords) {
    char delimiters[] = ",.!?;:\"'()[]{}<>";
    char *word = strtok(buffer, delimiters);

    while (word!= NULL && numWords > 0) {
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(word, frequencies[i].word) == 0) {
                frequencies[i].count++;
                break;
            }
        }

        if (i == numWords) {
            strcpy(frequencies[numWords - 1].word, word);
            frequencies[numWords - 1].count = 1;
            numWords++;
        }

        word = strtok(NULL, delimiters);
    }
}

void printFrequencies(WordFrequency *frequencies, int numWords) {
    printf("Word\tFrequency\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", frequencies[i].word, frequencies[i].count);
    }
}

int main() {
    FILE *file;
    char buffer[1024];
    WordFrequency frequencies[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    readFile(file, buffer, sizeof(buffer));
    countWords(buffer, frequencies, numWords);
    printFrequencies(frequencies, numWords);

    fclose(file);

    return 0;
}