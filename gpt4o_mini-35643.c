//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 256
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int size;
} WordCounter;

void initializeWordCounter(WordCounter *wc) {
    wc->size = 0;
}

int findWord(WordCounter *wc, const char *word) {
    for (int i = 0; i < wc->size; i++) {
        if (strcmp(wc->words[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void addWord(WordCounter *wc, const char *word) {
    int index = findWord(wc, word);
    if (index != -1) {
        wc->words[index].count++;
    } else if (wc->size < MAX_WORDS) {
        strcpy(wc->words[wc->size].word, word);
        wc->words[wc->size].count = 1;
        wc->size++;
    }
}

void processLine(WordCounter *wc, const char *line) {
    char *word;
    char buffer[MAX_LINE_LENGTH];
    strcpy(buffer, line);

    word = strtok(buffer, " \n");
    while (word != NULL) {
        addWord(wc, word);
        word = strtok(NULL, " \n");
    }
}

void printWordCounts(WordCounter *wc) {
    printf("\nWord Counts:\n");
    for (int i = 0; i < wc->size; i++) {
        printf("%s: %d\n", wc->words[i].word, wc->words[i].count);
    }
}

void sortWordCounts(WordCounter *wc) {
    for (int i = 0; i < wc->size - 1; i++) {
        for (int j = i + 1; j < wc->size; j++) {
            if (wc->words[i].count < wc->words[j].count) {
                WordCount temp = wc->words[i];
                wc->words[i] = wc->words[j];
                wc->words[j] = temp;
            }
        }
    }
}

void saveToFile(WordCounter *wc, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing\n");
        return;
    }
    
    for (int i = 0; i < wc->size; i++) {
        fprintf(file, "%s: %d\n", wc->words[i].word, wc->words[i].count);
    }
    
    fclose(file);
}

void processFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file.\n");
        return;
    }
    
    WordCounter wc;
    initializeWordCounter(&wc);
    
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        processLine(&wc, line);
    }
    fclose(file);
    
    sortWordCounts(&wc);
    printWordCounts(&wc);
    saveToFile(&wc, "word_counts.txt");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    processFile(argv[1]);
    
    return EXIT_SUCCESS;
}