//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_WORDS];
    int numWords;
} WordCloud;

void readWords(FILE *file, WordCloud *cloud) {
    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        int i, found = 0;
        for (i = 0; i < cloud->numWords; i++) {
            if (strcmp(word, cloud->words[i].word) == 0) {
                cloud->words[i].frequency++;
                found = 1;
                break;
            }
        }
        if (!found) {
            if (cloud->numWords >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }
            strcpy(cloud->words[cloud->numWords].word, word);
            cloud->words[cloud->numWords].frequency = 1;
            cloud->numWords++;
        }
    }
}

void displayWordCloud(WordCloud *cloud) {
    int i, maxFrequency = 0;
    for (i = 0; i < cloud->numWords; i++) {
        if (cloud->words[i].frequency > maxFrequency) {
            maxFrequency = cloud->words[i].frequency;
        }
    }
    for (i = 0; i < cloud->numWords; i++) {
        int size = (int) (log(cloud->words[i].frequency + 1) / log(maxFrequency + 1) * 20.0);
        printf("%s (%d)\n", cloud->words[i].word, size);
    }
}

int main() {
    WordCloud cloud;
    cloud.numWords = 0;
    FILE *inputFile;
    if ((inputFile = fopen("input.txt", "r")) == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }
    readWords(inputFile, &cloud);
    fclose(inputFile);
    displayWordCloud(&cloud);
    return 0;
}