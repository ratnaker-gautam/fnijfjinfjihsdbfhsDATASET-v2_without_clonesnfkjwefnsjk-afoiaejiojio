//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_WORD_COUNT 10000

int word_count = 0;
char words[MAX_WORD_COUNT][MAX_WORD_LENGTH];

void count_words(char *line) {
    char *word_start = line;
    char *word_end;
    while ((word_end = strpbrk(word_start, " \t\n\r\f\v"))!= NULL) {
        int word_length = word_end - word_start;
        if (word_length > 0) {
            strncpy(words[word_count], word_start, word_length);
            words[word_count][word_length] = '\0';
            word_count++;
        }
        word_start = word_end + 1;
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *filename = argv[1];

    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    if ((file = fopen(filename, "r")) == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        count_words(line);
    }

    fclose(file);

    printf("Total word count: %d\n", word_count);

    for (int i = 0; i < word_count; i++) {
        printf("%s\n", words[i]);
    }

    return 0;
}