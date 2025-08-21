//Falcon-180B DATASET v1.0 Category: Text processing ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 30

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *token;
    int num_words = 0;
    struct word_count word_counts[MAX_WORDS];
    int i;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Too many unique words.\n");
                exit(1);
            }
            strcpy(word_counts[num_words].word, token);
            word_counts[num_words].count = 1;
            num_words++;
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    printf("Word count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}