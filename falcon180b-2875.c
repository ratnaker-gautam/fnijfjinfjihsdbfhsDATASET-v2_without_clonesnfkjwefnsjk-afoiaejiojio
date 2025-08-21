//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int freq;
} Word;

int compareWords(const void *a, const void *b) {
    Word *w1 = (Word *)a;
    Word *w2 = (Word *)b;

    if (w1->freq > w2->freq)
        return -1;
    else if (w1->freq < w2->freq)
        return 1;
    else
        return 0;
}

int main() {
    FILE *fp;
    char line[1000];
    char word[MAX_WORD_LEN];
    Word words[MAX_WORDS];
    int i, j, k;
    int numWords = 0;
    int spamCount = 0;

    fp = fopen("spam.txt", "r");

    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        i = 0;
        while ((line[i]!= '\0') && (isspace(line[i])))
            i++;

        while ((line[i]!= '\0') && (!isspace(line[i]))) {
            j = 0;
            while ((line[i]!= '\0') && (!isspace(line[i]))) {
                word[j++] = tolower(line[i++]);
            }
            word[j] = '\0';

            for (k = 0; k < numWords; k++) {
                if (strcmp(words[k].word, word) == 0) {
                    words[k].freq++;
                    break;
                }
            }

            if (k == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    exit(1);
                }

                strcpy(words[numWords].word, word);
                words[numWords].freq = 1;
                numWords++;
            }
        }
    }

    fclose(fp);

    qsort(words, numWords, sizeof(Word), compareWords);

    for (i = 0; i < numWords; i++) {
        if (words[i].freq > 5) {
            printf("%s: %d\n", words[i].word, words[i].freq);
            spamCount++;
        }
    }

    if (spamCount == 0)
        printf("Not spam.\n");
    else
        printf("Spam.\n");

    return 0;
}