//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct Word {
    char *word;
    int count;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

void process_line(char *line) {
    char *token;
    char word[WORD_LENGTH];
    int i;

    token = strtok(line, " \t\n\r.,;:!?");

    while (token != NULL) {
        for (i = 0; i < num_words; i++) {
            if (strcmp(token, words[i].word) == 0) {
                words[i].count++;
                goto next_token;
            }
        }

        if (num_words >= MAX_WORDS) {
            fprintf(stderr, "Too many unique words in text file!\n");
            exit(EXIT_FAILURE);
        }

        words[num_words].word = malloc(strlen(token) + 1);
        strcpy(words[num_words].word, token);
        words[num_words].count = 1;

        num_words++;
next_token:
        token = strtok(NULL, " \t\n\r.,;:!?");
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <text_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    fp = fopen(argv[1], "r");

    if (fp == NULL) {
        perror("Error opening text file");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        process_line(line);
    }

    fclose(fp);

    printf("\nWord frequencies:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s : %d\n", words[i].word, words[i].count);
    }

    for (int i = 0; i < num_words; i++) {
        free(words[i].word);
    }

    return EXIT_SUCCESS;
}