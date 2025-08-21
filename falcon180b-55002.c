//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    int count;
    char word[MAX_WORD_LENGTH];
} Word;

Word words[MAX_WORDS];
int numWords = 0;

void readWords(FILE *file) {
    char ch;
    char word[MAX_WORD_LENGTH];
    int i = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word[i++] = tolower(ch);
        } else if (i > 0) {
            word[i] = '\0';
            addWord(word);
            i = 0;
        }
    }

    if (i > 0) {
        word[i] = '\0';
        addWord(word);
    }
}

void addWord(char *word) {
    int i;

    for (i = 0; i < numWords; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }

    if (numWords >= MAX_WORDS) {
        printf("Error: Too many words!\n");
        exit(1);
    }

    strcpy(words[numWords].word, word);
    words[numWords].count = 1;
    numWords++;
}

void printWords(int threshold) {
    int i;

    for (i = 0; i < numWords; i++) {
        if (words[i].count >= threshold) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    int threshold;

    if (argc!= 3) {
        printf("Usage: %s <input_file> <threshold>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: Could not open file '%s'!\n", argv[1]);
        return 1;
    }

    threshold = atoi(argv[2]);

    readWords(file);
    fclose(file);

    printWords(threshold);

    return 0;
}