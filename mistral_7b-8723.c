//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50
#define BUFFER_SIZE 1024

typedef struct Word {
    char *word;
    int count;
} Word;

void read_file(const char *filename, Word words[MAX_WORDS]);
void process_line(char line[], Word words[MAX_WORDS]);
int find_word(Word words[], char *word);
void free_memory(Word words[MAX_WORDS]);

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        exit(1);
    }

    Word words[MAX_WORDS];
    memset(words, 0, sizeof(words));

    clock_t start = clock();
    read_file(argv[1], words);
    clock_t end = clock();

    printf("Time taken to read file: %.2fs\n", (end - start) / CLOCKS_PER_SEC);

    free_memory(words);

    return 0;
}

void read_file(const char *filename, Word words[MAX_WORDS]) {
    FILE *file = fopen(filename, "r");

    if (!file) {
        perror("Error opening file");
        exit(1);
    }

    char line[BUFFER_SIZE];

    while (fgets(line, BUFFER_SIZE, file) != NULL) {
        process_line(line, words);
    }

    fclose(file);
}

void process_line(char line[], Word words[MAX_WORDS]) {
    char *token;
    char word[WORD_LENGTH];

    token = strtok(line, " \t\n\r.,;:!?");

    while (token != NULL) {
        strcpy(word, token);
        int index = find_word(words, word);

        if (index == -1) {
            words[index].word = malloc(strlen(word) + 1);
            strcpy(words[index].word, word);
            words[index].count = 1;
        } else {
            words[index].count++;
        }

        token = strtok(NULL, " \t\n\r.,;:!?");
    }
}

int find_word(Word words[], char *word) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i;
        }
    }

    return -1;
}

void free_memory(Word words[MAX_WORDS]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].word != NULL) {
            free(words[i].word);
        }
    }
}