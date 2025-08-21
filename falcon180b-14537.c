//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct WordCount {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *wordStart = line;
        char *wordEnd = strtok(line, " \t\r\n\f\v");
        while (wordEnd!= NULL) {
            int wordLength = strlen(wordEnd);
            if (wordLength > MAX_WORD_LENGTH) {
                printf("Error: Word '%s' is too long\n", wordEnd);
                fclose(file);
                return 1;
            }
            strcpy(words[numWords].word, wordEnd);
            words[numWords].count = 1;
            numWords++;
            wordStart = wordEnd + 1;
            wordEnd = strtok(wordStart, " \t\r\n\f\v");
        }
    }

    fclose(file);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}