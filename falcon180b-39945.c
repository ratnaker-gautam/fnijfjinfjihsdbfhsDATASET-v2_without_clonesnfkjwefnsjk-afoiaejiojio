//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void readResume(FILE* fp, char* buffer) {
    char ch;
    int i = 0;

    while ((ch = fgetc(fp))!= EOF) {
        if (isspace(ch)) {
            buffer[i] = '\0';
            i = 0;
        } else {
            buffer[i++] = tolower(ch);
        }
    }

    if (i > 0) {
        buffer[i] = '\0';
    }
}

int compareWords(const void* a, const void* b) {
    const WordFrequency* w1 = (const WordFrequency*)a;
    const WordFrequency* w2 = (const WordFrequency*)b;

    return strcmp(w1->word, w2->word);
}

void printTopWords(WordFrequency* frequencies, int numWords) {
    qsort(frequencies, numWords, sizeof(WordFrequency), compareWords);

    printf("Top %d most frequent words:\n", numWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", frequencies[i].word, frequencies[i].count);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <resume.txt>\n", argv[0]);
        return 1;
    }

    FILE* fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file '%s'.\n", argv[1]);
        return 1;
    }

    char buffer[MAX_WORD_LENGTH];
    WordFrequency frequencies[MAX_WORDS];
    int numWords = 0;

    while (fgets(buffer, sizeof(buffer), fp)!= NULL) {
        readResume(fp, buffer);

        char* word = strtok(buffer, ",.!?;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(frequencies[i].word, word) == 0) {
                    frequencies[i].count++;
                    break;
                }
            }

            if (i == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    break;
                }

                strncpy(frequencies[numWords].word, word, MAX_WORD_LENGTH);
                frequencies[numWords].count = 1;
                numWords++;
            }

            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(fp);

    if (numWords > 0) {
        printTopWords(frequencies, numWords);
    } else {
        printf("No words found in the resume.\n");
    }

    return 0;
}