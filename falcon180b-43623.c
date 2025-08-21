//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define DELIMITERS " \t\n\r\f\v.,;:!?()[]{}<>\"'\\"

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int count;
} WordCount;

void readFile(FILE* file, WordCount* wordCounts) {
    char buffer[MAX_WORD_LENGTH + 1];
    int wordIndex = 0;

    while (fgets(buffer, MAX_WORD_LENGTH + 1, file)!= NULL) {
        char* token = strtok(buffer, DELIMITERS);
        while (token!= NULL) {
            int length = strlen(token);
            if (length > 0 && length <= MAX_WORD_LENGTH) {
                strcpy(wordCounts[wordIndex].word, token);
                wordCounts[wordIndex].count++;
                wordIndex++;
            }
            if (wordIndex >= MAX_WORDS) {
                break;
            }
            token = strtok(NULL, DELIMITERS);
        }
    }
}

void sortWords(WordCount* wordCounts) {
    int i, j;
    WordCount temp;

    for (i = 0; i < MAX_WORDS - 1; i++) {
        for (j = i + 1; j < MAX_WORDS; j++) {
            if (wordCounts[i].count < wordCounts[j].count) {
                temp = wordCounts[i];
                wordCounts[i] = wordCounts[j];
                wordCounts[j] = temp;
            }
        }
    }
}

void printWords(WordCount* wordCounts) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    WordCount wordCounts[MAX_WORDS];
    readFile(file, wordCounts);
    fclose(file);

    sortWords(wordCounts);
    printWords(wordCounts);

    return 0;
}