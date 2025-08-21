//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000
#define MAX_WORDS 100

typedef struct {
    char *word;
    int freq;
} WordFreq;

int compareWords(const void *a, const void *b) {
    WordFreq *wordA = (WordFreq *)a;
    WordFreq *wordB = (WordFreq *)b;

    if (wordA->freq > wordB->freq) {
        return -1;
    } else if (wordA->freq < wordB->freq) {
        return 1;
    } else {
        return 0;
    }
}

void printWords(WordFreq *words, int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].freq);
    }
}

void searchFile(FILE *file, char *searchWord) {
    char line[MAX_SIZE];
    char delim[] = ",.?!;:";
    WordFreq words[MAX_WORDS];
    int numWords = 0;

    while (fgets(line, MAX_SIZE, file)) {
        char *token = strtok(line, delim);
        while (token!= NULL) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].freq++;
                    break;
                }
            }
            if (i == numWords) {
                if (numWords == MAX_WORDS) {
                    printf("Error: Maximum number of words reached.\n");
                    exit(1);
                }
                strcpy(words[numWords].word, token);
                words[numWords].freq = 1;
                numWords++;
            }
            token = strtok(NULL, delim);
        }
    }

    qsort(words, numWords, sizeof(WordFreq), compareWords);
    printWords(words, numWords);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <filename> <search word>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char *searchWord = argv[2];
    searchFile(file, searchWord);

    fclose(file);
    return 0;
}