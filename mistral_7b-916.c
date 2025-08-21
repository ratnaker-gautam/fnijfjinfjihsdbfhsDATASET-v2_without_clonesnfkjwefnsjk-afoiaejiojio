//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024
#define WORD_DELIMITERS " ,.!?\n"

typedef struct WordCount {
    char word[50];
    int count;
} WordCount;

void readFile(FILE *fp, WordCount *wordCountArray, int *numWords) {
    char buffer[MAX_BUFFER_SIZE];
    int numWordsTemp = 0;

    fgets(buffer, MAX_BUFFER_SIZE, fp);
    while (!feof(fp)) {
        char *token = strtok(buffer, WORD_DELIMITERS);
        while (token != NULL) {
            int i = 0;
            for (; i < *numWords; i++) {
                if (strcmp(token, wordCountArray[i].word) == 0) {
                    wordCountArray[i].count++;
                    break;
                }
            }
            if (i == *numWords) {
                if (strlen(token) > 49) {
                    printf("Warning: Word '%s' is too long.\n", token);
                }
                wordCountArray = realloc(wordCountArray, sizeof(WordCount) * ((*numWords) + 1));
                strcpy(wordCountArray[*numWords].word, token);
                (*numWords)++;
                wordCountArray[*numWords - 1].count = 1;
            }
            token = strtok(NULL, WORD_DELIMITERS);
        }
        fgets(buffer, MAX_BUFFER_SIZE, fp);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Unable to open file '%s'\n", argv[1]);
        return 1;
    }

    WordCount *wordCountArray = NULL;
    int numWords = 0;

    readFile(fp, wordCountArray, &numWords);

    printf("Word count for file '%s':\n", argv[1]);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCountArray[i].word, wordCountArray[i].count);
    }

    free(wordCountArray);
    fclose(fp);

    return 0;
}