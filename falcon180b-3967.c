//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    FILE *fp;
    char line[1000];
    char word[MAX_WORD_LEN];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i, j;

    fp = fopen("example.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        i = 0;
        while ((line[i]!= '\0') && (line[i]!= '\n')) {
            if (isalpha(line[i])) {
                strcpy(word, &line[i]);
                while (isalpha(line[i])) {
                    i++;
                    strcat(word, &line[i]);
                }
                i++;
            } else {
                i++;
            }
        }
        if (numWords >= MAX_WORDS) {
            printf("Maximum number of words reached.\n");
            break;
        }
        for (j = 0; j < numWords; j++) {
            if (strcmp(words[j].word, word) == 0) {
                words[j].count++;
                break;
            }
        }
        if (j == numWords) {
            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;
        }
    }

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Word\tCount\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    fclose(fp);

    return 0;
}