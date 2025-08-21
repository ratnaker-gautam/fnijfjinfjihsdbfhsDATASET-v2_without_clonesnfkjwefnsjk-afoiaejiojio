//Falcon-180B DATASET v1.0 Category: File handling ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordA = a;
    const WordCount* wordB = b;

    return strcmp(wordA->word, wordB->word);
}

void printTopWords(WordCount* words, int numWords) {
    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Top %d words:\n", numWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    WordCount words[MAX_WORD_LENGTH];
    int numWords = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char* word = strtok(line, " \t\n\r\f\v,.!?;:\"'");
        while (word!= NULL) {
            int len = strlen(word);
            if (len > MAX_WORD_LENGTH) {
                len = MAX_WORD_LENGTH;
            }

            strncpy(words[numWords].word, word, len);
            words[numWords].word[len] = '\0';
            words[numWords].count++;

            numWords++;

            if (numWords >= MAX_WORD_LENGTH) {
                break;
            }

            word = strtok(NULL, " \t\n\r\f\v,.!?;:\"'");
        }
    }

    fclose(file);

    printTopWords(words, numWords);

    return 0;
}