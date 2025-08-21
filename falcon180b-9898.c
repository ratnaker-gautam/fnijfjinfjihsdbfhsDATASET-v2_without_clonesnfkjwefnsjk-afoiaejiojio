//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 1000
#define MAX_LINE_LENGTH 10000

int countWords(char* line);

int main(int argc, char* argv[]) {
    FILE* file;
    char line[MAX_LINE_LENGTH];
    int totalWords = 0;

    if (argc < 2) {
        printf("Error: Please specify a file to count words.\n");
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        totalWords += countWords(line);
    }

    printf("Total number of words: %d\n", totalWords);

    fclose(file);
    return 0;
}

int countWords(char* line) {
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;

    char* p = strtok(line, " \t\n\r\f\v,.?!;:\"'");
    while (p!= NULL) {
        strcpy(word, p);
        p = strtok(NULL, " \t\n\r\f\v,.?!;:\"'");
        if (strcmp(word, "")!= 0) {
            wordCount++;
        }
    }

    return wordCount;
}