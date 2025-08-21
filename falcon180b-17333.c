//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000
#define MIN_WORD_LEN 3
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int frequency;
} WordFrequency;

void readFile(FILE* file, char* buffer, int maxSize) {
    int ch;
    int bufferIndex = 0;
    while ((ch = fgetc(file))!= EOF) {
        if (bufferIndex >= maxSize - 1) {
            printf("Warning: Buffer overflow!\n");
            break;
        }
        buffer[bufferIndex++] = tolower(ch);
    }
    buffer[bufferIndex] = '\0';
}

void countWords(char* buffer, WordFrequency* frequencies, int numFrequencies) {
    char* wordStart = buffer;
    while (*wordStart!= '\0') {
        if (isspace(*wordStart)) {
            *wordStart = '\0';
        }
        int i;
        for (i = 0; i < numFrequencies; i++) {
            if (strcmp(frequencies[i].word, wordStart) == 0) {
                frequencies[i].frequency++;
                break;
            }
        }
        if (i == numFrequencies) {
            if (numFrequencies >= MAX_WORDS) {
                printf("Warning: Maximum number of words reached!\n");
                return;
            }
            strcpy(frequencies[numFrequencies].word, wordStart);
            frequencies[numFrequencies].frequency = 1;
            numFrequencies++;
        }
        wordStart++;
    }
}

void printFrequencies(WordFrequency* frequencies, int numFrequencies) {
    printf("Word\tFrequency\n");
    for (int i = 0; i < numFrequencies; i++) {
        printf("%s\t%d\n", frequencies[i].word, frequencies[i].frequency);
    }
}

int main() {
    FILE* file;
    char buffer[1000000];
    WordFrequency frequencies[MAX_WORDS];
    int numFrequencies = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file!\n");
        exit(1);
    }

    readFile(file, buffer, sizeof(buffer));
    countWords(buffer, frequencies, numFrequencies);

    printFrequencies(frequencies, numFrequencies);

    fclose(file);
    return 0;
}