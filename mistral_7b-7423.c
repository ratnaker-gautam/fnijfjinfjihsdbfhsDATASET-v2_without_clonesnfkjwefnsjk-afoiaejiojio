//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: brave
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define WORD_SEPARATOR " ,.!?\n;:\"'()[]{}<>"
#define MAX_WORD_COUNT 10000
#define WORD_LENGTH_LIMIT 100

typedef struct {
    char word[WORD_LENGTH_LIMIT];
    int count;
} word_t;

void split_line(char line[], word_t words[], int *num_words) {
    int i = 0, j = 0, word_index = 0;
    char current_word[WORD_LENGTH_LIMIT];

    memset(words, 0, sizeof(word_t) * MAX_WORD_COUNT);

    for (; i < MAX_LINE_LENGTH && line[i] != '\0'; i++) {
        if (isspace(line[i])) {
            if (j > 0) {
                words[word_index].count++;
                word_index++;
                memset(current_word, 0, sizeof(current_word));
                j = 0;
            }
            continue;
        }

        current_word[j++] = line[i];

        if (j + WORD_LENGTH_LIMIT - 1 < WORD_LENGTH_LIMIT)
            continue;

        if (strchr(WORD_SEPARATOR, line[i]) != NULL) {
            if (j > 0) {
                strcpy(words[word_index].word, current_word);
                words[word_index].count++;
                word_index++;
                memset(current_word, 0, sizeof(current_word));
                j = 0;
            }

            if (word_index >= MAX_WORD_COUNT) {
                fprintf(stderr, "Maximum number of words reached.\n");
                exit(EXIT_FAILURE);
            }
        }
    }

    if (j > 0) {
        strcpy(words[word_index].word, current_word);
        words[word_index].count++;
        (*num_words)++;
    }
}

void print_word_counts(word_t words[], int num_words) {
    int i;

    printf("\nWord counts:\n");

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char **argv) {
    int fd, num_words = 0;
    char line[MAX_LINE_LENGTH];
    word_t words[MAX_WORD_COUNT];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    fd = open(argv[1], O_RDONLY);

    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, MAX_LINE_LENGTH, fd) != NULL) {
        split_line(line, words, &num_words);
    }

    close(fd);

    print_word_counts(words, num_words);

    return EXIT_SUCCESS;
}