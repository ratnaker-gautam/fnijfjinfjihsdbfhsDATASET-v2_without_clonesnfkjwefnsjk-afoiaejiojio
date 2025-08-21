//Falcon-180B DATASET v1.0 Category: File handling ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    const WordFrequency* w1 = a;
    const WordFrequency* w2 = b;
    return strcmp(w1->word, w2->word);
}

int main() {
    FILE* file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    WordFrequency* wordFrequencies = NULL;
    int numWords = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char* word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(wordFrequencies[i].word, word) == 0) {
                    wordFrequencies[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                WordFrequency* newWordFrequency = realloc(wordFrequencies, sizeof(WordFrequency) * (numWords + 1));
                if (newWordFrequency == NULL) {
                    printf("Error allocating memory.\n");
                    return 1;
                }
                wordFrequencies = newWordFrequency;
                strncpy(wordFrequencies[numWords].word, word, MAX_WORD_LENGTH - 1);
                wordFrequencies[numWords].word[MAX_WORD_LENGTH - 1] = '\0';
                wordFrequencies[numWords].count = 1;
                numWords++;
            }
            word = strtok(NULL, ",.!?;:");
        }
    }

    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    printf("Word frequencies:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }

    free(wordFrequencies);
    fclose(file);

    return 0;
}