//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initializeWordCounts(WordCount *wordCounts) {
    for (int i = 0; i < 26; i++) {
        wordCounts[i].count = 0;
    }
}

void updateWordCounts(WordCount *wordCounts, char *word) {
    int index = tolower(word[0]) - 'a';
    wordCounts[index].count++;
}

void printWordCounts(WordCount *wordCounts) {
    printf("Word count:\n");
    for (int i = 0; i < 26; i++) {
        if (wordCounts[i].count > 0) {
            printf("%c - %d\n", i + 'a', wordCounts[i].count);
        }
    }
}

bool isWord(char *word) {
    int length = strlen(word);
    if (length <= 0 || length > MAX_WORD_LENGTH) {
        return false;
    }
    for (int i = 0; i < length; i++) {
        if (!isalpha(word[i])) {
            return false;
        }
    }
    return true;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    WordCount wordCounts[26];
    initializeWordCounts(wordCounts);

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (isWord(word)) {
                updateWordCounts(wordCounts, word);
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    printWordCounts(wordCounts);

    fclose(file);
    return 0;
}