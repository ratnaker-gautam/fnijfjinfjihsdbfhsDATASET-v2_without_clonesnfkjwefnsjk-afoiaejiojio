//Falcon-180B DATASET v1.0 Category: Text processing ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_LINE_LENGTH];
    int count;
} WordCount;

void read_file(FILE *fp, char *filename) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        printf("%s", line);
    }
}

void tokenize_line(char *line, char **tokens, int max_tokens) {
    int i = 0;
    char *token = strtok(line, " ");
    while (token!= NULL && i < max_tokens) {
        tokens[i] = token;
        i++;
        token = strtok(NULL, " ");
    }
}

void count_words(char *filename, char *word, int *count) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char *tokens[MAX_NUM_WORDS];
        int num_tokens = 0;
        tokenize_line(line, tokens, MAX_NUM_WORDS);
        for (int i = 0; i < num_tokens; i++) {
            if (strcmp(tokens[i], word) == 0) {
                (*count)++;
            }
        }
    }
    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc!= 4) {
        printf("Usage: %s filename word\n", argv[0]);
        exit(1);
    }
    char *filename = argv[1];
    char *word = argv[2];
    int count = 0;
    count_words(filename, word, &count);
    printf("The word '%s' appears %d times in the file '%s'.\n", word, count, filename);
    return 0;
}