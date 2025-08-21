//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 1024

void count_words(char *buffer) {
    int word_count = 0;
    int in_word = 0;
    int i;

    for (i = 0; buffer[i] != '\0'; ++i) {
        if (isspace(buffer[i])) {
            if (in_word) {
                ++word_count;
                in_word = 0;
            }
        } else {
            if (!in_word) {
                in_word = 1;
            }
        }
    }

    if (in_word) {
        ++word_count;
    }

    printf("Number of words: %d\n", word_count);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    char buffer[BUFFER_SIZE];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, sizeof(char), BUFFER_SIZE, file)) > 0) {
        count_words(buffer);
    }

    fclose(file);

    return 0;
}