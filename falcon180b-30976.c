//Falcon-180B DATASET v1.0 Category: Database querying ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

typedef struct {
    char *word;
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;
    return strcmp(wc1->word, wc2->word);
}

void countWords(char *text, WordCount *wordCounts, int maxWords) {
    char *word = strtok(text, ",.?!;:");
    int numWords = 0;

    while (word!= NULL && numWords < maxWords) {
        word = strtok(NULL, ",.?!;:");
        numWords++;
    }

    qsort(wordCounts, numWords, sizeof(WordCount), compare);
}

int main() {
    FILE *fp;
    char ch;
    char text[100000];
    int i = 0;

    fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while ((ch = fgetc(fp))!= EOF) {
        text[i++] = tolower(ch);
    }

    text[i] = '\0';
    fclose(fp);

    WordCount wordCounts[MAX_WORDS];
    countWords(text, wordCounts, MAX_WORDS);

    printf("Word\tCount\n");
    for (i = 0; i < MAX_WORDS && wordCounts[i].word!= NULL; i++) {
        printf("%s\t%d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}