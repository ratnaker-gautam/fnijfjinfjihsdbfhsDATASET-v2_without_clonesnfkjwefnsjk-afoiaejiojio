//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    WordFrequency* wordA = (WordFrequency*)a;
    WordFrequency* wordB = (WordFrequency*)b;
    return strcmp(wordA->word, wordB->word);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char* line = NULL;
    size_t lineSize = 0;
    ssize_t read;

    WordFrequency* words = malloc(MAX_WORDS * sizeof(WordFrequency));
    int numWords = 0;

    while ((read = getline(&line, &lineSize, file))!= -1) {
        char* wordStart = line;
        char* wordEnd = strtok(line, ",.?!;:\"'");
        while (wordEnd!= NULL) {
            int wordLength = wordEnd - wordStart;
            if (wordLength > MAX_WORD_LENGTH) {
                wordLength = MAX_WORD_LENGTH;
            }
            strncpy(words[numWords].word, wordStart, wordLength);
            words[numWords].word[wordLength] = '\0';
            words[numWords].frequency++;
            numWords++;

            wordStart = wordEnd + 1;
            wordEnd = strtok(NULL, ",.?!;:\"'");
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    free(line);
    free(words);

    return 0;
}