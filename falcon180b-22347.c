//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    char input[100000];
    char *word;
    int wordCount = 0;
    WordCount *wordArray = (WordCount *)malloc(MAX_WORDS * sizeof(WordCount));

    printf("Enter the text to be analyzed: ");
    fgets(input, 100000, stdin);

    char *token = strtok(input, ",.?!;:");
    while (token!= NULL) {
        word = strtok(token, ",.?!;:");
        while (word!= NULL) {
            if (wordCount == MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }
            strcpy(wordArray[wordCount].word, word);
            wordArray[wordCount].count = 1;
            wordCount++;
            word = strtok(NULL, ",.?!;:");
        }
        token = strtok(NULL, ",.?!;:");
    }

    qsort(wordArray, wordCount, sizeof(WordCount), compareWords);

    printf("Spam detection results:\n");
    for (int i = 0; i < wordCount; i++) {
        if (wordArray[i].count > 10) {
            printf("%s: %d\n", wordArray[i].word, wordArray[i].count);
        }
    }

    free(wordArray);
    return 0;
}