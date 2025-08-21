//MISTRAL-7B DATASET v1.0 Category: Data mining ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_FILE_SIZE 1024 * 1024
#define WORD_SIZE 64
#define BUFFER_SIZE 1024

typedef struct {
    char word[WORD_SIZE];
    int count;
} Word;

Word *words;
int num_words;
int fd;
char buffer[BUFFER_SIZE];
int i, j;

void read_file(char *filename) {
    fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    while (read(fd, buffer, BUFFER_SIZE) > 0) {
        char *token = strtok(buffer, " \t\n\r.");
        while (token != NULL) {
            int pos = 0;
            while (pos < num_words && strcmp(words[pos].word, token) != 0) {
                pos++;
            }
            if (pos == num_words) {
                words = realloc(words, sizeof(Word) * (num_words + 1));
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            } else {
                words[pos].count++;
            }
            token = strtok(NULL, " \t\n\r.");
        }
    }

    close(fd);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    read_file(argv[1]);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    free(words);

    return EXIT_SUCCESS;
}