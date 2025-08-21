//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *w1 = (WordCount *)a;
    WordCount *w2 = (WordCount *)b;
    return strcmp(w1->word, w2->word);
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    WordCount *wordArray = (WordCount *)malloc(MAX_WORDS * sizeof(WordCount));
    memset(wordArray, 0, MAX_WORDS * sizeof(WordCount));

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int length = strlen(token);
            if (length > MAX_WORD_LENGTH) {
                length = MAX_WORD_LENGTH;
            }
            strncpy(word, token, length);
            word[length] = '\0';
            WordCount *wordPtr = bsearch(word, wordArray, wordCount, sizeof(WordCount), compareWords);
            if (wordPtr == NULL) {
                if (wordCount >= MAX_WORDS) {
                    printf("Error: too many unique words.\n");
                    fclose(file);
                    return 1;
                }
                strcpy(wordArray[wordCount].word, word);
                wordArray[wordCount].count = 1;
                wordCount++;
            } else {
                wordPtr->count++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    qsort(wordArray, wordCount, sizeof(WordCount), compareWords);

    printf("Word count:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordArray[i].word, wordArray[i].count);
    }

    fclose(file);
    free(wordArray);
    return 0;
}