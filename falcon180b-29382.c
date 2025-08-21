//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

void loadWords(struct WordFrequency words[], int numWords, char filename[]) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error loading words from file.\n");
        exit(1);
    }

    int wordCount = 0;
    while (fscanf(file, "%s", words[wordCount].word)!= EOF) {
        wordCount++;
    }
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <text_file>\n", argv[0]);
        return 1;
    }

    char text[100000];
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    int fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);

    fread(text, fileSize, 1, file);
    fclose(file);

    struct WordFrequency words[MAX_WORDS];
    int numWords = 0;

    char *token = strtok(text, ",.?!;:");
    while (token!= NULL) {
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(words[i].word, token) == 0) {
                words[i].frequency++;
                break;
            }
        }

        if (i == numWords) {
            if (numWords >= MAX_WORDS) {
                printf("Too many unique words.\n");
                return 1;
            }

            strcpy(words[numWords].word, token);
            words[numWords].frequency = 1;
            numWords++;
        }

        token = strtok(NULL, ",.?!;:");
    }

    int totalWords = 0;
    for (int i = 0; i < numWords; i++) {
        totalWords += words[i].frequency;
    }

    printf("Total words: %d\n", totalWords);

    for (int i = 0; i < numWords; i++) {
        double frequencyPercentage = (double)words[i].frequency / totalWords * 100.0;
        printf("%s: %d (%0.2f%%)\n", words[i].word, words[i].frequency, frequencyPercentage);
    }

    return 0;
}