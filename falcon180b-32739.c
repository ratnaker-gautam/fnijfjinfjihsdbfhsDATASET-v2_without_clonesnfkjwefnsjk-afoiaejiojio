//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    Word *wordA = (Word *)a;
    Word *wordB = (Word *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    Word words[MAX_WORDS];
    int numWords = 0;
    int i;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        int wordStart = 0;
        int wordLength = 0;

        for (i = 0; i < strlen(line); i++) {
            if (isspace(line[i])) {
                if (wordLength > 0) {
                    word[wordLength] = '\0';
                    strcpy(words[numWords].word, word);
                    words[numWords].count = 1;
                    numWords++;
                    wordLength = 0;
                    wordStart = i + 1;
                }
            } else {
                if (wordLength >= MAX_WORD_LENGTH - 1) {
                    break;
                }
                word[wordLength++] = tolower(line[i]);
            }
        }

        if (wordLength > 0) {
            word[wordLength] = '\0';
            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;
        }
    }

    qsort(words, numWords, sizeof(Word), compareWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(file);

    return 0;
}