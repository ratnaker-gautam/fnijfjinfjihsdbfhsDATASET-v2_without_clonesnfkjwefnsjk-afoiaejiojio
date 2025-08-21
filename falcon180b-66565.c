//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = (const WordFrequency*)a;
    const WordFrequency* wordB = (const WordFrequency*)b;
    return strcmp(wordA->word, wordB->word);
}

void readWordsFromFile(FILE* file, WordFrequency* words) {
    char line[MAX_WORD_LENGTH];
    char* word;
    while (fgets(line, sizeof(line), file)) {
        word = strtok(line, ",.?!;:\"'");
        while (word!= NULL) {
            int length = strlen(word);
            if (length > MAX_WORD_LENGTH) {
                length = MAX_WORD_LENGTH;
            }
            strncpy(words->word, word, length);
            words->word[length] = '\0';
            words->count++;
            words++;
            word = strtok(NULL, ",.?!;:\"'");
        }
    }
}

void sortWords(WordFrequency* words, int numWords) {
    qsort(words, numWords, sizeof(WordFrequency), compareWords);
}

void printWordFrequency(WordFrequency* words, int numWords) {
    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }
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

    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    readWordsFromFile(file, words);
    numWords = numWords < MAX_WORDS? numWords : MAX_WORDS;

    sortWords(words, numWords);
    printWordFrequency(words, numWords);

    fclose(file);
    return 0;
}