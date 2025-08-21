//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: realistic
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

int compare(const void* a, const void* b) {
    WordCount* wordA = (WordCount*)a;
    WordCount* wordB = (WordCount*)b;

    if (wordA->count > wordB->count) {
        return -1;
    } else if (wordA->count < wordB->count) {
        return 1;
    } else {
        return 0;
    }
}

void processWord(char* word) {
    int length = strlen(word);

    if (length > 0) {
        if (isalpha(word[0])) {
            word[length - 1] = '\0';
        }
    }
}

int main(int argc, char** argv) {
    FILE* inputFile;
    char line[1024];
    WordCount words[MAX_WORDS];
    int numWords = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");

    if (inputFile == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char* word = strtok(line, ",.!?;:\"'");

        while (word!= NULL) {
            processWord(word);

            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            } else if (numWords == 0) {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            } else {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }

            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(inputFile);

    qsort(words, numWords, sizeof(WordCount), compare);

    printf("Word count:\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}