//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    FILE *inputFile;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int i, j, k;
    WordFrequency words[MAX_WORDS];

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        j = 0;
        k = 0;

        while (line[j]!= '\0') {
            if (isalpha(line[j])) {
                word[k++] = tolower(line[j]);
            }

            j++;

            if (k == MAX_WORD_LENGTH) {
                break;
            }
        }

        word[k] = '\0';

        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(words[i].word, word) == 0) {
                words[i].count++;
                break;
            }
        }

        if (i == MAX_WORDS) {
            for (i = 0; i < MAX_WORDS; i++) {
                if (words[i].count == 0) {
                    strcpy(words[i].word, word);
                    words[i].count = 1;
                    break;
                }
            }
        }
    }

    fclose(inputFile);

    printf("Word\tFrequency\n");

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s\t%d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}