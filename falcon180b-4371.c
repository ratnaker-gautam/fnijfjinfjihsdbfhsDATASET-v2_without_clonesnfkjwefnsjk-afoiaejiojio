//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 100

struct WordCount {
    char word[MAX_WORD_LEN];
    int count;
};

int compare(const void *a, const void *b) {
    struct WordCount *wc1 = (struct WordCount *) a;
    struct WordCount *wc2 = (struct WordCount *) b;

    return strcmp(wc1->word, wc2->word);
}

void addWord(char *line, struct WordCount *wordCounts, int *numWords) {
    char *word = strtok(line, ",.?!;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < *numWords; i++) {
            if (strcmp(wordCounts[i].word, word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }
        if (i == *numWords) {
            if (*numWords >= MAX_WORDS) {
                printf("Error: Too many words!\n");
                exit(1);
            }
            strncpy(wordCounts[*numWords].word, word, MAX_WORD_LEN);
            wordCounts[*numWords].count = 1;
            (*numWords)++;
        }
        word = strtok(NULL, ",.?!;:");
    }
}

void printWordCounts(struct WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(struct WordCount), compare);

    printf("Word\tCount\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[1024];
    struct WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file!\n");
        exit(1);
    }

    while (fgets(line, 1024, fp)!= NULL) {
        addWord(line, wordCounts, &numWords);
    }

    fclose(fp);

    printWordCounts(wordCounts, numWords);

    return 0;
}