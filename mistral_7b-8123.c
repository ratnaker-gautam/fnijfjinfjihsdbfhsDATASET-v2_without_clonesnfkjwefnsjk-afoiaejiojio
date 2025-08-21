//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_SIZE 50

typedef struct {
    char word[WORD_SIZE];
    int count;
} word_t;

void read_file(FILE *fp, word_t words[MAX_WORDS]) {
    char line[1024];
    char *token;
    int index = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        token = strtok(line, " \t\n,.;:!?");
        while (token != NULL) {
            strcpy(words[index].word, token);
            words[index].count = 1;
            index++;
            if (index >= MAX_WORDS) {
                fprintf(stderr, "Too many words in file!\n");
                exit(1);
            }

            token = strtok(NULL, " \t\n,.;:!?");
        }
    }
}

void process_words(word_t words[MAX_WORDS]) {
    int i, j;
    word_t temp;

    for (i = 0; i < MAX_WORDS - 1; i++) {
        for (j = i + 1; j < MAX_WORDS; j++) {
            if (strcmp(words[i].word, words[j].word) < 0) {
                temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    for (i = 0; i < MAX_WORDS; i++) {
        printf("\033[1;%dm%s\033[0m ", words[i].count + 30, words[i].word);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    FILE *fp;
    word_t words[MAX_WORDS];

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    read_file(fp, words);
    process_words(words);

    fclose(fp);
    return 0;
}