//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <logfile>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    char line[1024];
    WordCount words[MAX_WORDS];
    memset(words, 0, sizeof(words));

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token = strtok(line, " \t\n");
        while (token!= NULL) {
            int i;
            for (i = 0; i < MAX_WORD_LENGTH - 1 && isalnum(token[i]); i++) {
                words[i].word[i] = tolower(token[i]);
            }
            words[i].word[i] = '\0';
            words[i].count++;
            i++;

            while (i < MAX_WORDS && strcmp(words[i - 1].word, words[i].word) == 0) {
                words[i].count += words[i - 1].count;
                memmove(&words[i], &words[i - 1], sizeof(WordCount));
            }

            token = strtok(NULL, " \t\n");
        }
    }

    fclose(fp);

    qsort(words, MAX_WORDS, sizeof(WordCount), compareWords);

    printf("Word\tCount\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s\t%d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}