//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *word1 = (WordFrequency *)a;
    WordFrequency *word2 = (WordFrequency *)b;
    return strcmp(word1->word, word2->word);
}

int main(int argc, char **argv) {
    FILE *file;
    char ch;
    char word[MAX_WORD_LENGTH];
    int i, j;
    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word[0] = tolower(ch);
            i = 0;
            while ((ch = fgetc(file))!= EOF && isalnum(ch)) {
                if (isalpha(ch)) {
                    word[++i] = tolower(ch);
                }
            }
            word[i] = '\0';

            for (j = 0; j < numWords; j++) {
                if (strcmp(word, words[j].word) == 0) {
                    words[j].count++;
                    break;
                }
            }

            if (j == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    break;
                }
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}