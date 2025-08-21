//Falcon-180B DATASET v1.0 Category: Text processing ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;

    if (wc1->count > wc2->count)
        return -1;
    else if (wc1->count < wc2->count)
        return 1;
    else
        return 0;
}

int main() {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            strcpy(word, token);
            // Convert word to lowercase
            for (i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }
            // Check if word is already in array
            int found = 0;
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            // Add new word to array if not found
            if (!found) {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
                if (numWords >= MAX_WORDS) {
                    printf("Error: Maximum number of words reached.\n");
                    exit(1);
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    // Sort words by frequency
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print word count
    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}