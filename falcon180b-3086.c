//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: genious
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORD_LEN 64
#define MAX_LINE_LEN 1024

struct Word {
    char word[MAX_WORD_LEN];
    int count;
};

int compareWords(const void *a, const void *b) {
    const struct Word *wordA = a;
    const struct Word *wordB = b;
    return strcmp(wordA->word, wordB->word);
}

void countWords(const char *filename, struct Word *wordTable, int tableSize) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, file)!= NULL) {
        char *word = strtok(line, " \t\n\r");
        while (word!= NULL) {
            int wordLen = strlen(word);
            if (wordLen > MAX_WORD_LEN) {
                printf("Warning: word \"%s\" is too long, truncating\n", word);
                wordLen = MAX_WORD_LEN;
            }
            strncpy(wordTable[hash(word) % tableSize].word, word, MAX_WORD_LEN);
            wordTable[hash(word) % tableSize].count++;
            word = strtok(NULL, " \t\n\r");
        }
    }

    fclose(file);
}

int hash(const char *word) {
    int hash = 0;
    while (*word) {
        hash = (hash * 31) ^ tolower(*word++);
    }
    return hash;
}

void printWordTable(const struct Word *wordTable, int tableSize) {
    qsort(wordTable, tableSize, sizeof(struct Word), compareWords);

    for (int i = 0; i < tableSize; i++) {
        if (wordTable[i].count > 0) {
            printf("%-20s %d\n", wordTable[i].word, wordTable[i].count);
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    struct Word wordTable[1000]; // adjust table size as needed
    countWords(argv[1], wordTable, sizeof(wordTable) / sizeof(wordTable[0]));
    printWordTable(wordTable, sizeof(wordTable) / sizeof(wordTable[0]));

    return 0;
}