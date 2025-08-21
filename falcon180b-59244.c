//Falcon-180B DATASET v1.0 Category: Text processing ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(FILE *file, char *buffer, int buffer_size) {
    int ch;
    int index = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (index >= buffer_size - 1) {
            fprintf(stderr, "Error: Buffer overflow!\n");
            exit(1);
        }
        buffer[index++] = ch;
    }

    buffer[index] = '\0';
}

void tokenize(char *buffer, WordCount words[], int max_words) {
    char *token;
    int word_count = 0;

    token = strtok(buffer, ",.?!;:\"'");

    while (token!= NULL && word_count < max_words) {
        if (strlen(token) > 0) {
            strcpy(words[word_count].word, token);
            words[word_count].count = 1;
            word_count++;
        }

        token = strtok(NULL, ",.?!;:\"'");
    }
}

void print_word_counts(WordCount words[], int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE *file;
    char buffer[MAX_WORD_LENGTH * 100];
    WordCount words[MAX_WORDS];
    int num_words = 0;

    file = fopen("example.txt", "r");

    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file!\n");
        exit(1);
    }

    read_file(file, buffer, sizeof(buffer));

    tokenize(buffer, words, MAX_WORDS);

    print_word_counts(words, num_words);

    fclose(file);

    return 0;
}