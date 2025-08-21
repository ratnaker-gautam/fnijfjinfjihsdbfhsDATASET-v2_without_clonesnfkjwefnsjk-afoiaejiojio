//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32

int count_words(char *line) {
    int count = 0;
    char *word;
    char *p = line;

    while ((word = strtok(p, " \t\n\r\f\v"))!= NULL) {
        if (strlen(word) > 0) {
            count++;
        }
        p = NULL;
    }

    return count;
}

int count_lines(FILE *file) {
    int count = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        count++;
    }

    return count;
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int line_count = 0;
    int word_count = 0;

    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_count++;
        word_count += count_words(line);
    }

    printf("Total lines: %d\n", line_count);
    printf("Total words: %d\n", word_count);

    fclose(file);
    return 0;
}