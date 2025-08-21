//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} Word;

int compareWords(const void* a, const void* b) {
    Word* wordA = (Word*)a;
    Word* wordB = (Word*)b;

    return strcmp(wordA->word, wordB->word);
}

void printWords(Word* words, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main() {
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    Word words[MAX_WORDS];
    int count = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char* word = strtok(line, " ");
        while (word!= NULL) {
            if (count >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }

            int length = strlen(word);
            if (length > MAX_WORD_LENGTH) {
                printf("Word is too long: %s\n", word);
                break;
            }

            strcpy(words[count].word, word);
            words[count].frequency = 1;

            count++;

            word = strtok(NULL, " ");
        }
    }

    fclose(file);

    qsort(words, count, sizeof(Word), compareWords);

    printf("Indexing complete.\n");
    printf("Number of words: %d\n", count);
    printWords(words, count);

    return 0;
}