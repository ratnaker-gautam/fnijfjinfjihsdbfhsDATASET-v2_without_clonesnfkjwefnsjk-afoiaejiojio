//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compareWords(const void *a, const void *b) {
    struct WordFrequency *word1 = (struct WordFrequency *)a;
    struct WordFrequency *word2 = (struct WordFrequency *)b;

    return strcmp(word1->word, word2->word);
}

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char inputBuffer[1024];
    char *token;
    int i = 0;
    struct WordFrequency words[MAX_WORDS];

    inputFile = fopen(argv[1], "r");

    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(inputBuffer, sizeof(inputBuffer), inputFile)!= NULL) {
        token = strtok(inputBuffer, ",.?!;:");

        while (token!= NULL) {
            strcpy(words[i].word, token);
            words[i].frequency++;
            i++;

            if (i == MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    qsort(words, i, sizeof(struct WordFrequency), compareWords);

    for (int j = 0; j < i; j++) {
        printf("%s: %d\n", words[j].word, words[j].frequency);
    }

    return 0;
}