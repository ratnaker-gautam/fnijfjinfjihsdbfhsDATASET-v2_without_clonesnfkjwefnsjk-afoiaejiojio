//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_NUM_WORDS 10000

/* Function to count words in a line */
int countWordsInLine(char* line) {
    int numWords = 0;
    char* wordStart = line;
    while (numWords < MAX_NUM_WORDS && *wordStart!= '\0') {
        if (isalpha(*wordStart)) {
            while (isalnum(*(wordStart + 1))) {
                wordStart++;
            }
            numWords++;
        } else {
            wordStart++;
        }
    }
    return numWords;
}

/* Function to read a file and count words */
int countWordsInFile(FILE* file) {
    char line[MAX_LINE_LENGTH];
    int numWords = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int wordsInLine = countWordsInLine(line);
        numWords += wordsInLine;
    }
    return numWords;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    int numWords = countWordsInFile(file);

    printf("Number of words in file '%s': %d\n", argv[1], numWords);

    fclose(file);
    return 0;
}