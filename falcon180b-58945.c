//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: happy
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
    FILE *file;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:\"'");
        while (token!= NULL) {
            int len = strlen(token);
            if (len > 0 && isalpha(token[0])) {
                strcpy(word, toupper(token));
                WordCount wc;
                strcpy(wc.word, word);
                wc.count = 1;

                int i;
                for (i = 0; i < numWords; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].count++;
                        break;
                    }
                }

                if (i == numWords) {
                    if (numWords >= MAX_WORDS) {
                        printf("Too many words, ignoring: %s\n", word);
                    } else {
                        memcpy(&words[numWords], &wc, sizeof(WordCount));
                        numWords++;
                    }
                }
            }
            token = strtok(NULL, ",.?!;:\"'");
        }
    }

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Word count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%-30s %d\n", words[i].word, words[i].count);
    }

    fclose(file);
    return 0;
}