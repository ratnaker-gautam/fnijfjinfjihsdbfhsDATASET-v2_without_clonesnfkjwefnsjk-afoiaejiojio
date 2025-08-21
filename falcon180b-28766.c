//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORDS 10

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

int main() {
    char line[MAX_LINE_LENGTH];
    char word[MAX_LINE_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int totalWords = 0;
    int i;

    printf("Enter movie reviews one line at a time.\nPress enter to finish.\n");
    while (fgets(line, MAX_LINE_LENGTH, stdin)) {
        totalWords += strlen(line);
        char *p = strtok(line, " ");
        while (p!= NULL && numWords < MAX_WORDS) {
            strcpy(word, p);
            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }
            words[numWords].word = strdup(word);
            words[numWords].count = 1;
            numWords++;
            p = strtok(NULL, " ");
        }
    }

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Total words: %d\n", totalWords);
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}