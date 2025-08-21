//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>
#include <stdbool.h>

#define BUFFER_SIZE 256
#define MAX_CHAR 128

typedef struct {
    char key;
    int count;
} char_freq_t;

void init_freq_table(char_freq_t *freq_table) {
    for (int i = 0; i < MAX_CHAR; ++i) {
        freq_table[i].key = (char)i;
        freq_table[i].count = 0;
    }
}

int is_valid_file(const char *filename) {
    struct stat file_stat;

    if (stat(filename, &file_stat) < 0) {
        if (errno != ENOENT) {
            perror("Error in checking file validity");
            exit(EXIT_FAILURE);
        }
        return false;
    }

    return S_ISREG(file_stat.st_mode);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char_freq_t freq_table[MAX_CHAR];
    init_freq_table(freq_table);

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    bool eof = false;

    while (!eof) {
        ssize_t bytes_read = read(fd, buffer, BUFFER_SIZE - 1);

        if (bytes_read < 0) {
            perror("Error reading file");
            exit(EXIT_FAILURE);
        }

        if (bytes_read == 0) {
            eof = true;
            continue;
        }

        buffer[bytes_read] = '\0';

        for (int i = 0; i < bytes_read; ++i) {
            int index = (int)buffer[i];
            if (index < 0 || index >= MAX_CHAR) {
                fprintf(stderr, "Invalid character encountered: %c\n", buffer[i]);
                exit(EXIT_FAILURE);
            }

            freq_table[index].count++;
        }
    }

    close(fd);

    printf("Character frequencies:\n");
    for (int i = 0; i < MAX_CHAR; ++i) {
        printf("%c: %d\n", freq_table[i].key, freq_table[i].count);
    }

    return EXIT_SUCCESS;
}