//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

struct WordCount {
    char word[MAX_WORD_LENGTH];
    int count;
};

void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int isWordCharacter(char c) {
    return isalnum(c) || c == '-';
}

void addWord(struct WordCount *wordCountArray, int *uniqueWords, const char *word) {
    for (int i = 0; i < *uniqueWords; i++) {
        if (strcmp(wordCountArray[i].word, word) == 0) {
            wordCountArray[i].count++;
            return;
        }
    }
    // New word found
    strcpy(wordCountArray[*uniqueWords].word, word);
    wordCountArray[*uniqueWords].count = 1;
    (*uniqueWords)++;
}

void countWords(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    struct WordCount wordCountArray[MAX_WORDS];
    int uniqueWords = 0;
    char word[MAX_WORD_LENGTH];
    int index = 0;
    char c;

    while ((c = fgetc(file)) != EOF) {
        if (isWordCharacter(c)) {
            if (index < MAX_WORD_LENGTH - 1) {
                word[index++] = c;
            }
        } else {
            if (index > 0) {
                word[index] = '\0';
                toLowercase(word);
                addWord(wordCountArray, &uniqueWords, word);
                index = 0;
            }
        }
    }

    // Check if the last word is captured
    if (index > 0) {
        word[index] = '\0';
        toLowercase(word);
        addWord(wordCountArray, &uniqueWords, word);
    }

    fclose(file);

    printf("Word Count for file: %s\n", filename);
    for (int i = 0; i < uniqueWords; i++) {
        printf("%s: %d\n", wordCountArray[i].word, wordCountArray[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    countWords(argv[1]);

    return 0;
}