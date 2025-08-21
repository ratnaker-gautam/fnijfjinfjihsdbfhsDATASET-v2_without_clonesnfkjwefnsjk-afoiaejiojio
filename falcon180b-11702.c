//Falcon-180B DATASET v1.0 Category: Data mining ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_WORDS 10000
#define MIN_WORD_LEN 3
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    if (wordA->frequency > wordB->frequency) {
        return -1;
    } else if (wordA->frequency < wordB->frequency) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *inputFile;
    char line[100];
    char word[MAX_WORD_LEN];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i;

    srand(time(NULL));

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            if (strlen(token) >= MIN_WORD_LEN && strlen(token) <= MAX_WORD_LEN) {
                for (i = 0; i < numWords; i++) {
                    if (strcmp(words[i].word, token) == 0) {
                        words[i].frequency++;
                        break;
                    }
                }
                if (i == numWords) {
                    strcpy(words[numWords].word, token);
                    words[numWords].frequency = 1;
                    numWords++;
                    if (numWords == MAX_WORDS) {
                        printf("Warning: Maximum number of words reached.\n");
                        break;
                    }
                }
            }
            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(inputFile);

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    printf("Top 10 most frequent words:\n");
    for (i = 0; i < 10 && i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}