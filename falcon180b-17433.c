//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: calm
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void readFile(FILE *file, WordFrequency words[], int *wordCount) {
    char line[100];
    while (fgets(line, 100, file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < *wordCount; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].frequency++;
                    break;
                }
            }
            if (i == *wordCount) {
                if (*wordCount >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    exit(1);
                }
                strcpy(words[*wordCount].word, word);
                words[*wordCount].frequency = 1;
                (*wordCount)++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
}

void sortWords(WordFrequency words[], int wordCount) {
    int i, j;
    for (i = 0; i < wordCount - 1; i++) {
        for (j = i + 1; j < wordCount; j++) {
            if (words[j].frequency > words[i].frequency) {
                WordFrequency temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

void printWords(WordFrequency words[], int wordCount) {
    int i;
    for (i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    WordFrequency words[MAX_WORDS];
    int wordCount = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    readFile(file, words, &wordCount);
    fclose(file);

    sortWords(words, wordCount);
    printWords(words, wordCount);

    return 0;
}