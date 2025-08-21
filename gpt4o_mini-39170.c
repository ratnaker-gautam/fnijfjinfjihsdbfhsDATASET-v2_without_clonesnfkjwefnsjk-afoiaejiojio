//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_FILENAME_LENGTH 100
#define MAX_BUFFER_SIZE 1024

typedef struct {
    int lines;
    int words;
    int characters;
} WordCount;

void initializeWordCount(WordCount *wc) {
    wc->lines = 0;
    wc->words = 0;
    wc->characters = 0;
}

void processFile(const char *filename, WordCount *wc) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char buffer[MAX_BUFFER_SIZE];
    int inWord = 0;

    while (fgets(buffer, sizeof(buffer), file)) {
        wc->lines++;
        wc->characters += strlen(buffer);

        for (int i = 0; buffer[i] != '\0'; i++) {
            if (isspace(buffer[i])) {
                if (inWord) {
                    wc->words++;
                    inWord = 0;
                }
            } else {
                inWord = 1;
            }
        }
        if (inWord) {
            wc->words++;
            inWord = 0;
        }
    }

    fclose(file);
}

void printWordCount(const WordCount *wc, const char *filename) {
    printf("File: %s\n", filename);
    printf("Lines: %d\n", wc->lines);
    printf("Words: %d\n", wc->words);
    printf("Characters: %d\n", wc->characters);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    WordCount wc;
    initializeWordCount(&wc);

    for (int i = 1; i < argc; i++) {
        processFile(argv[i], &wc);
        printWordCount(&wc, argv[i]);
        initializeWordCount(&wc); // reset for next file
    }

    return EXIT_SUCCESS;
}