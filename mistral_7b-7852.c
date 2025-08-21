//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1024
#define MAX_WORDS 50
#define MAX_LENGTH 50

typedef struct {
    char word[MAX_LENGTH];
    int count;
} word_t;

void process_line(char *line, word_t words[MAX_WORDS]) {
    int num_words = 0;
    char *token;

    token = strtok(line, " \t\n.,;:!?");
    while (token != NULL) {
        if (num_words >= MAX_WORDS) {
            fprintf(stderr, "Too many words in line.\n");
            exit(EXIT_FAILURE);
        }
        strcpy(words[num_words].word, token);
        words[num_words].count = 1;
        num_words++;
        token = strtok(NULL, " \t\n.,;:!?");
    }

    for (int i = 0; i < num_words; i++) {
        for (int j = i + 1; j < num_words; j++) {
            if (strcmp(words[i].word, words[j].word) == 0) {
                words[i].count++;
                words[j].count--;
            }
        }
    }
}

int main() {
    char line[MAX_LINE];
    char lines[MAX_LINE * 10]; // assuming 10 lines at most
    word_t words[MAX_WORDS];

    int num_lines = 0;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (num_lines >= 10) {
            fprintf(stderr, "Too many lines.\n");
            exit(EXIT_FAILURE);
        }
        strcpy(lines + num_lines * MAX_LINE, line);
        process_line(line, words);
        num_lines++;
    }

    printf("Word frequencies:\n");
    for (int i = 0; i < num_lines; i++) {
        printf("Line %d:\n", i + 1);
        for (int j = 0; j < MAX_WORDS; j++) {
            if (words[j].count > 0) {
                printf("\t%s: %d\n", words[j].word, words[j].count);
            }
        }
    }

    return 0;
}