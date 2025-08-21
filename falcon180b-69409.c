//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: sophisticated
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* word1 = a;
    const WordCount* word2 = b;

    return strcmp(word1->word, word2->word);
}

int main() {
    FILE* file = fopen("input.txt", "r");
    char line[1024];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;

    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        int i = 0;
        int inWord = 0;

        for (int j = 0; j < strlen(line); j++) {
            char c = tolower(line[j]);

            if (isalpha(c)) {
                if (!inWord) {
                    inWord = 1;
                    strncpy(word, &line[j], MAX_WORD_LENGTH);
                } else {
                    strncat(word, &line[j], MAX_WORD_LENGTH);
                }
            } else {
                inWord = 0;

                if (strlen(word) > 0) {
                    if (numWords >= MAX_WORDS) {
                        printf("Too many unique words\n");
                        return 1;
                    }

                    strcpy(words[numWords].word, word);
                    words[numWords].count = 1;
                    numWords++;
                }

                word[0] = '\0';
            }
        }

        if (inWord) {
            if (numWords >= MAX_WORDS) {
                printf("Too many unique words\n");
                return 1;
            }

            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}