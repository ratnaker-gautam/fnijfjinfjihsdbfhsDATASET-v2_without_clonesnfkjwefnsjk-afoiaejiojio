//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 50000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *word1 = a;
    const WordCount *word2 = b;

    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *file;
    char line[100];
    char word[MAX_WORD_LEN];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, 100, file)!= NULL) {
        int inWord = 0;
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                if (!inWord) {
                    strcpy(word, &line[i]);
                    inWord = 1;
                } else {
                    strcat(word, &line[i]);
                }
            } else {
                inWord = 0;
                if (strlen(word) > 0) {
                    numWords++;
                    if (numWords >= MAX_WORDS) {
                        printf("Reached maximum number of words\n");
                        exit(1);
                    }
                    strcpy(words[numWords - 1].word, word);
                    words[numWords - 1].count = 1;
                }
                memset(word, 0, MAX_WORD_LEN);
            }
        }
        if (inWord && strlen(word) > 0) {
            numWords++;
            if (numWords >= MAX_WORDS) {
                printf("Reached maximum number of words\n");
                exit(1);
            }
            strcpy(words[numWords - 1].word, word);
            words[numWords - 1].count = 1;
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}