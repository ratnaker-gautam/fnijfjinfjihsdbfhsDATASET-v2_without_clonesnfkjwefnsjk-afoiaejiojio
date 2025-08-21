//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void readWordsFromFile(FILE *file, WordFrequency words[MAX_WORDS]) {
    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                    break;
                }
            }
            int wordIndex = 0;
            while (words[wordIndex].word[0]!= '\0' && strcmp(word, words[wordIndex].word)!= 0) {
                wordIndex++;
            }
            if (words[wordIndex].word[0] == '\0') {
                strcpy(words[wordIndex].word, word);
                words[wordIndex].count = 1;
            } else {
                words[wordIndex].count++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
}

void sortWordsByFrequency(WordFrequency words[MAX_WORDS]) {
    int i, j;
    WordFrequency temp;
    for (i = 0; i < MAX_WORDS - 1; i++) {
        for (j = i + 1; j < MAX_WORDS; j++) {
            if (words[j].count > words[i].count) {
                temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

void printWordFrequencies(WordFrequency words[MAX_WORDS]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].word[0]!= '\0') {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    WordFrequency words[MAX_WORDS];
    readWordsFromFile(file, words);
    fclose(file);
    sortWordsByFrequency(words);
    printWordFrequencies(words);
    return 0;
}