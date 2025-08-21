//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

typedef struct {
    char *filename;
    FILE *file;
    int numWords;
    WordFrequency words[MAX_WORDS];
} TextFile;

void initializeWords(TextFile *textFile) {
    for (int i = 0; i < MAX_WORDS; i++) {
        textFile->words[i].count = 0;
    }
}

void readWords(TextFile *textFile) {
    char word[MAX_WORD_LENGTH];
    while (fscanf(textFile->file, "%s", word)!= EOF) {
        for (int i = 0; i < strlen(word); i++) {
            if (isalpha(word[i])) {
                word[i] = tolower(word[i]);
            }
        }
        int index = hash(word);
        if (index >= 0 && index < MAX_WORDS) {
            textFile->words[index].count++;
        }
    }
}

int hash(char *word) {
    int hash = 0;
    for (int i = 0; i < strlen(word); i++) {
        hash += word[i];
    }
    return hash % MAX_WORDS;
}

void printWords(TextFile *textFile) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (textFile->words[i].count > 0) {
            printf("%s: %d\n", textFile->words[i].word, textFile->words[i].count);
        }
    }
}

int main(int argc, char **argv) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    TextFile textFile;
    textFile.filename = argv[1];
    textFile.file = fopen(textFile.filename, "r");
    if (textFile.file == NULL) {
        printf("Error opening file: %s\n", textFile.filename);
        return 1;
    }

    initializeWords(&textFile);
    readWords(&textFile);
    printWords(&textFile);

    fclose(textFile.file);
    return 0;
}