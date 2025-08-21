//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 30

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    const Word *wordA = a;
    const Word *wordB = b;

    return strcmp(wordA->word, wordB->word);
}

int main(int argc, char *argv[]) {
    FILE *file;
    char *line = NULL;
    size_t len = 0;
    char word[MAX_WORD_LENGTH];
    int wordIndex = 0;
    Word words[MAX_WORDS];
    int numWords = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while ((getline(&line, &len, file))!= -1) {
        char *token = strtok(line, ",.!?;:\"'");

        while (token!= NULL) {
            int i;
            for (i = 0; i < strlen(token); i++) {
                if (!isalpha(token[i])) {
                    token[i] = '\0';
                    break;
                }
            }

            if (strlen(token) > MAX_WORD_LENGTH) {
                token[MAX_WORD_LENGTH - 1] = '\0';
            }

            strcpy(word, token);

            Word *wordPtr = bsearch(word, words, numWords, sizeof(Word), compareWords);

            if (wordPtr == NULL) {
                if (numWords == MAX_WORDS) {
                    printf("Maximum number of words reached\n");
                    break;
                }

                wordPtr = &words[numWords++];
                strcpy(wordPtr->word, word);
                wordPtr->count = 1;
            } else {
                wordPtr->count++;
            }

            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(Word), compareWords);

    printf("Total words: %d\n", numWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}