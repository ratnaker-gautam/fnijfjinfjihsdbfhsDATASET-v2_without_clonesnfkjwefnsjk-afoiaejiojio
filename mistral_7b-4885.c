//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void toLowerCase(char *str) {
    int i;
    for (i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

int isCWordStart(char c) {
    return (c == 'C' || c == 'c');
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1024];
    char word[WORD_LENGTH];
    Word wordList[MAX_WORDS];
    int i, j, index;
    int numWords = 0;

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        toLowerCase(line);
        i = 0;
        index = -1;
        while (line[i] != '\0') {
            if (isCWordStart(line[i])) {
                if (index != -1) {
                    wordList[index].count++;
                    strncpy(wordList[index].word, word, WORD_LENGTH);
                    word[0] = '\0';
                }
                strncpy(word, &line[i], WORD_LENGTH);
                index = numWords++;
            }
            else {
                strncat(word, &line[i], 1);
            }
            i++;
        }
        if (index != -1 && word[0] != '\0') {
            wordList[index].count++;
            strncpy(wordList[index].word, word, WORD_LENGTH);
            word[0] = '\0';
        }
    }

    fclose(file);

    printf("Oh my, look at these astonishingly frequent C-words in the file %s:\n", argv[1]);
    for (i = 0; i < numWords; i++) {
        printf("'%s' appears %d times! Wow, I didn't see that coming!\n", wordList[i].word, wordList[i].count);
    }

    return 0;
}