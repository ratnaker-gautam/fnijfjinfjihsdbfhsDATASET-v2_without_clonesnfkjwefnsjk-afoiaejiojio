//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void readFile(FILE* file, char* buffer) {
    int ch;
    int i = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            buffer[i++] = tolower(ch);
        } else if (i > 0) {
            buffer[i] = '\0';
            i = 0;
        }
    }

    if (i > 0) {
        buffer[i] = '\0';
    }
}

void countWords(char* buffer, WordFrequency* frequencies) {
    char* word = strtok(buffer, ",.!?;:");

    while (word!= NULL) {
        int j;
        for (j = 0; j < MAX_WORD_LENGTH; j++) {
            if (frequencies[j].word[0] == '\0') {
                strcpy(frequencies[j].word, word);
                frequencies[j].count = 1;
                break;
            }
        }

        if (frequencies[j].word[0] == '\0') {
            printf("Too many unique words (max %d)\n", MAX_WORD_LENGTH);
            exit(1);
        }

        word = strtok(NULL, ",.!?;:");
    }
}

void displayFrequencies(WordFrequency* frequencies) {
    int i;

    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        if (frequencies[i].word[0]!= '\0') {
            printf("%s: %d\n", frequencies[i].word, frequencies[i].count);
        }
    }
}

int main(int argc, char* argv[]) {
    FILE* file;
    char buffer[10000];
    WordFrequency frequencies[MAX_WORD_LENGTH];

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    readFile(file, buffer);
    countWords(buffer, frequencies);
    displayFrequencies(frequencies);

    fclose(file);

    return 0;
}