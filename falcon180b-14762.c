//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define WORD_LEN 20

typedef struct {
    char word[WORD_LEN];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *word1 = a;
    const WordFrequency *word2 = b;

    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *file;
    char line[1000];
    char word[WORD_LEN];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                word[i] = tolower(line[i]);
            } else {
                word[i] = '\0';
                break;
            }
        }

        if (strlen(word) > 0) {
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].frequency++;
                    break;
                }
            }

            if (i == numWords) {
                strncpy(words[numWords].word, word, WORD_LEN);
                words[numWords].frequency = 1;
                numWords++;
            }
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    printf("Word\tFrequency\n");

    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }

    return 0;
}