//Falcon-180B DATASET v1.0 Category: File handling ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;
    WordCount *wordArray = NULL;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *token = strtok(line, ",.!?;:\"'()[]{}<>");
        while (token!= NULL) {
            int len = strlen(token);
            if (len > MAX_WORD_LENGTH) {
                printf("Error: Word too long.\n");
                exit(1);
            }
            strcpy(word, token);
            word[len-1] = '\0'; // remove trailing whitespace
            wordCount++;

            // check if word already exists in array
            WordCount *found = bsearch(word, wordArray, wordCount, sizeof(WordCount), compareWords);
            if (found == NULL) {
                // word not found, add to array
                wordArray = realloc(wordArray, sizeof(WordCount) * (wordCount+1));
                found = &wordArray[wordCount-1];
                strcpy(found->word, word);
                found->count = 1;
            } else {
                // word found, increment count
                found->count++;
            }

            token = strtok(NULL, ",.!?;:\"'()[]{}<>");
        }
    }

    fclose(file);

    // sort array by word
    qsort(wordArray, wordCount, sizeof(WordCount), compareWords);

    // print word count
    printf("Word\tCount\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s\t%d\n", wordArray[i].word, wordArray[i].count);
    }

    // free memory
    free(wordArray);

    return 0;
}