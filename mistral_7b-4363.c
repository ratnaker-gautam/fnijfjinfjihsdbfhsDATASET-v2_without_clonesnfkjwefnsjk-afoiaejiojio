//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define BUFFER_SIZE 4096

static bool is_whitespace(char c) {
    return (c == ' ' || c == '\t' || c == '\n');
}

static void count_words(const char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Couldn't open file");
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    size_t bytes_read = 0;
    size_t words_count = 0;

    while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0) {
        const char *start = buffer;
        while (*start && is_whitespace(*start)) start++;
        const char *current = start;

        while (*current && !is_whitespace(*current)) current++;
        if (*current) {
            size_t word_length = current - start;
            words_count++;
            if (words_count < 2)
                printf("Word %zu: %.*s\n", words_count, (int)word_length, start);
        }

        if (bytes_read < BUFFER_SIZE) break;
    }

    close(fd);
    printf("Total words: %zu\n", words_count);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    count_words(argv[1]);
    return EXIT_SUCCESS;
}