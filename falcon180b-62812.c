//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    WordCount words[26]; // assuming English alphabet has 26 letters

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    memset(words, 0, sizeof(WordCount) * 26);

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        int i = 0;
        while (line[i]!= '\0') {
            if (isalpha(line[i])) {
                line[i] = tolower(line[i]);
                if (i < MAX_WORD_LENGTH - 1) {
                    strncat(words[line[i] - 'a'].word, &line[i], 1);
                    i++;
                }
            } else {
                i++;
            }
        }
    }

    fclose(inputFile);

    printf("Word\tCount\n");
    for (int i = 0; i < 26; i++) {
        if (words[i].word[0]!= '\0') {
            printf("%s\t%d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}