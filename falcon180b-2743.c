//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN + 1];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    const Word *w1 = a;
    const Word *w2 = b;

    return strcmp(w1->word, w2->word);
}

int main() {
    FILE *fp;
    char line[100];
    char word[MAX_WORD_LEN + 1];
    int i, j, k, wordCount;
    Word words[MAX_WORDS];

    fp = fopen("dictionary.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open dictionary file.\n");
        exit(1);
    }

    i = 0;
    while (fgets(line, sizeof(line), fp)!= NULL) {
        k = 0;
        word[k] = tolower(line[0]);
        k++;

        while (line[k]!= '\n' && line[k]!= '\0') {
            if (isalpha(line[k])) {
                word[k] = tolower(line[k]);
                k++;
            } else {
                word[k] = '\0';
            }
        }

        for (j = 0; j < i; j++) {
            if (strcmp(words[j].word, word) == 0) {
                words[j].count++;
                break;
            }
        }

        if (j == i) {
            strcpy(words[i].word, word);
            words[i].count = 1;
            i++;
        }
    }

    fclose(fp);

    wordCount = 0;
    qsort(words, i, sizeof(Word), compareWords);

    for (j = 0; j < i; j++) {
        if (words[j].count > 1) {
            printf("%s: %d\n", words[j].word, words[j].count);
            wordCount += words[j].count;
        }
    }

    printf("Total words: %d\n", wordCount);

    return 0;
}