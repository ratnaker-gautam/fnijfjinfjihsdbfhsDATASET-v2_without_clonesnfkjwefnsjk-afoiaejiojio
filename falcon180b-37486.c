//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 100
#define MAX_PATTERNS 10
#define MAX_CHARACTERS 50

typedef struct {
    char *pattern;
    int size;
    int characters;
} Pattern;

Pattern patterns[MAX_PATTERNS] = {{"*", 1, 1}, {"+", 2, 2}, {"-", 3, 3}, {"=", 4, 4}, {"!", 5, 5}, {"@", 6, 6}, {"#", 7, 7}, {"$", 8, 8}, {"%", 9, 9}, {"^", 10, 10}};

int main() {
    srand(time(NULL));
    int numPatterns = rand() % MAX_PATTERNS + 1;
    int numRows = rand() % 10 + 1;
    int numColumns = rand() % 10 + 1;

    printf("Number of patterns: %d\n", numPatterns);
    printf("Number of rows: %d\n", numRows);
    printf("Number of columns: %d\n", numColumns);

    for (int i = 0; i < numPatterns; i++) {
        printf("Pattern %d:\n", i+1);
        printf("Size: %d\n", patterns[i].size);
        printf("Characters: %d\n", patterns[i].characters);
    }

    printf("\n");

    for (int i = 0; i < numRows; i++) {
        for (int j = 0; j < numColumns; j++) {
            int patternIndex = rand() % numPatterns;
            int patternSize = patterns[patternIndex].size;
            int patternCharacters = patterns[patternIndex].characters;

            char pattern[patternSize];
            int patternIndex2 = 0;

            for (int k = 0; k < patternSize; k++) {
                pattern[k] = patterns[patternIndex].pattern[k];
                if (pattern[k] == '*' || pattern[k] == '+' || pattern[k] == '-' || pattern[k] == '=' || pattern[k] == '!' || pattern[k] == '@' || pattern[k] == '#' || pattern[k] == '$' || pattern[k] == '%' || pattern[k] == '^') {
                    patternIndex2++;
                }
            }

            printf("%c", pattern[rand() % patternSize]);
        }
        printf("\n");
    }

    return 0;
}