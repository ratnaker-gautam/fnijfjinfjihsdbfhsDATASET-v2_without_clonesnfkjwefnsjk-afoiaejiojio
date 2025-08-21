//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char *words[MAX_WORDS]; 
    int wordCount; 
} WordList;

void initializeWordList(WordList *wl) {
    wl->wordCount = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        wl->words[i] = NULL;
    }
}

void addWord(WordList *wl, const char *word) {
    if (wl->wordCount < MAX_WORDS) {
        wl->words[wl->wordCount] = malloc(strlen(word) + 1);
        strcpy(wl->words[wl->wordCount], word);
        wl->wordCount++;
    }
}

void freeWordList(WordList *wl) {
    for (int i = 0; i < wl->wordCount; i++) {
        free(wl->words[i]);
    }
}

int isValidWord(const char *word) {
    for (int i = 0; word[i] != '\0'; i++) {
        if (!isalpha(word[i])) {
            return 0; // Not a valid word
        }
    }
    return 1; // Valid word
}

void processLine(char *line, WordList *wl) {
    char *token = strtok(line, " \n");
    while (token != NULL) {
        if (isValidWord(token)) {
            addWord(wl, token);
        }
        token = strtok(NULL, " \n");
    }
}

void printWordList(const WordList *wl) {
    for (int i = 0; i < wl->wordCount; i++) {
        printf("%s\n", wl->words[i]);
    }
}

int compareWords(const void *a, const void *b) {
    return strcmp(*(const char **)a, *(const char **)b);
}

void sortWordList(WordList *wl) {
    qsort(wl->words, wl->wordCount, sizeof(char *), compareWords);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    WordList wl;
    initializeWordList(&wl);

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        processLine(line, &wl);
    }

    fclose(file);

    sortWordList(&wl);
    printWordList(&wl);
    freeWordList(&wl);

    return EXIT_SUCCESS;
}