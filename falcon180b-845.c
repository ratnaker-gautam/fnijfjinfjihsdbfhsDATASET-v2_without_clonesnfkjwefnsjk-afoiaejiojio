//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LEN 100
#define MAX_WORD_COUNT 100000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char word[MAX_WORD_LEN];
    char line[1000];
    WordCount words[MAX_WORD_COUNT];
    int wordCount = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int len = strlen(token);
            if (len > MAX_WORD_LEN) {
                len = MAX_WORD_LEN;
            }
            strncpy(word, token, len);
            word[len] = '\0';
            for (int i = 0; i < len; i++) {
                word[i] = tolower(word[i]);
            }
            bool found = false;
            for (int i = 0; i < wordCount; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    found = true;
                    break;
                }
            }
            if (!found) {
                if (wordCount >= MAX_WORD_COUNT) {
                    printf("Error: Maximum word count reached.\n");
                    return 1;
                }
                strcpy(words[wordCount].word, word);
                words[wordCount].count = 1;
                wordCount++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    qsort(words, wordCount, sizeof(WordCount), compareWords);

    printf("Word\tCount\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    fclose(file);
    return 0;
}