//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char* word;
    int frequency;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    WordFrequency* wordA = (WordFrequency*)a;
    WordFrequency* wordB = (WordFrequency*)b;

    return strcmp(wordA->word, wordB->word);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int wordCount = 0;
        char* words[MAX_WORD_LENGTH];
        char* word = strtok(line, " ");
        while (word!= NULL) {
            if (strlen(word) > 0) {
                words[wordCount++] = strdup(word);
            }
            word = strtok(NULL, " ");
        }

        qsort(words, wordCount, sizeof(char*), compareWords);

        for (int i = 0; i < wordCount; i++) {
            printf("%s: %d\n", words[i], 1);
        }
    }

    fclose(file);
    return 0;
}