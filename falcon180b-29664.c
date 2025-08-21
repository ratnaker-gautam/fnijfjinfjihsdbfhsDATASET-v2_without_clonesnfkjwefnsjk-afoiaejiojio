//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 1000
#define MAX_LINE_LENGTH 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *token;
    WordCount word_counts[MAX_WORD_COUNT];
    int num_words = 0;
    int i;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        num_words = 0;
        token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (num_words >= MAX_WORD_COUNT) {
                printf("Warning: Reached maximum number of words (%d)\n", MAX_WORD_COUNT);
                break;
            }
            strcpy(word_counts[num_words].word, token);
            word_counts[num_words].count = 1;
            num_words++;
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(file);

    printf("Word Count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}