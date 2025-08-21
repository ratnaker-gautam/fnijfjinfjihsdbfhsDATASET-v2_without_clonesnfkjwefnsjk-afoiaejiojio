//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *inputFile;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int i, j, wordCount, maxWordCount;
    WordCount wordFrequency[MAX_WORDS];

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: Cannot open input file.\n");
        exit(1);
    }

    wordCount = 0;
    maxWordCount = 0;

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        i = 0;
        while (i < strlen(line)) {
            if (isalpha(line[i])) {
                j = 0;
                while (isalpha(line[i]) && j < MAX_WORD_LENGTH) {
                    word[j] = tolower(line[i]);
                    i++;
                    j++;
                }
                word[j] = '\0';

                for (int k = 0; k < wordCount; k++) {
                    if (strcmp(word, wordFrequency[k].word) == 0) {
                        wordFrequency[k].count++;
                        break;
                    }
                }

                if (wordCount == MAX_WORDS) {
                    printf("Error: Maximum number of words exceeded.\n");
                    exit(1);
                }

                strcpy(wordFrequency[wordCount].word, word);
                wordFrequency[wordCount].count = 1;
                wordCount++;
            } else {
                i++;
            }
        }
    }

    fclose(inputFile);

    printf("Word\tFrequency\n");

    for (int i = 0; i < wordCount; i++) {
        printf("%s\t%d\n", wordFrequency[i].word, wordFrequency[i].count);
    }

    return 0;
}