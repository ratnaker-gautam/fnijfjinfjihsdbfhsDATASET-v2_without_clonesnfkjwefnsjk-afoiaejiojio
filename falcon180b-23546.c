//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32
#define MAX_WORD_COUNT 1024

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 2;
    }

    char line[MAX_LINE_LENGTH];
    WordCount words[MAX_WORD_COUNT];
    int numWords = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *word = strtok(line, " \t\n\r\f");
        while (word!= NULL) {
            int len = strlen(word);
            if (len >= MAX_WORD_LENGTH) {
                printf("Error: Word '%s' is too long.\n", word);
                return 3;
            }

            bool found = false;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    found = true;
                    break;
                }
            }

            if (!found) {
                if (numWords >= MAX_WORD_COUNT) {
                    printf("Error: Too many unique words.\n");
                    return 4;
                }

                strncpy(words[numWords].word, word, MAX_WORD_LENGTH);
                words[numWords].word[MAX_WORD_LENGTH - 1] = '\0';
                words[numWords].count = 1;
                numWords++;
            }

            word = strtok(NULL, " \t\n\r\f");
        }
    }

    fclose(file);

    printf("Total words: %d\n", numWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}