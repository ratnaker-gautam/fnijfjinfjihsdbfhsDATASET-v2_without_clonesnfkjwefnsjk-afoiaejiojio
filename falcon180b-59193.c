//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordA = (const WordCount*)a;
    const WordCount* wordB = (const WordCount*)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE* file;
    char line[1024];
    char* word;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: maximum number of words exceeded.\n");
                fclose(file);
                return 1;
            }

            int wordLength = strlen(word);

            if (wordLength > MAX_WORD_LENGTH) {
                printf("Error: word is too long.\n");
                fclose(file);
                return 1;
            }

            strcpy(words[numWords].word, word);
            words[numWords].count = 1;

            numWords++;

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}