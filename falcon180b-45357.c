//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: protected
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LEN 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFrequency;

void loadWords(char *filename, WordFrequency *words) {
    FILE *f;
    char line[MAX_WORD_LEN];
    int i = 0;

    f = fopen(filename, "r");
    if (f == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_WORD_LEN, f)!= NULL) {
        line[strcspn(line, "\n")] = '\0'; // remove newline character
        words[i].word[0] = tolower(line[0]); // convert to lowercase
        strcpy(&words[i].word[1], &line[1]); // skip first character
        words[i].count = 1;
        i++;
    }

    fclose(f);
}

void sortWords(WordFrequency *words, int n) {
    int i, j;
    WordFrequency temp;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (strcmp(words[i].word, words[j].word) > 0) {
                temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

void printWords(WordFrequency *words, int n) {
    int i;

    for (i = 0; i < n; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    WordFrequency words[MAX_WORDS];
    int n = 0;

    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    loadWords(argv[1], words);
    sortWords(words, n);
    printWords(words, n);

    return 0;
}