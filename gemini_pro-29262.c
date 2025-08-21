//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1000000

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    char *buffer = malloc(MAX_FILE_SIZE);
    if (buffer == NULL) {
        printf("Error allocating memory for file buffer\n");
        fclose(file);
        return 1;
    }

    size_t file_size = fread(buffer, 1, MAX_FILE_SIZE, file);
    if (file_size == 0) {
        printf("Error reading file %s\n", argv[1]);
        free(buffer);
        fclose(file);
        return 1;
    }

    fclose(file);

    int word_count = 0;
    int in_word = 0;
    for (size_t i = 0; i < file_size; i++) {
        char c = buffer[i];
        if (c == ' ' || c == '\n' || c == '\t') {
            in_word = 0;
        } else if (!in_word) {
            word_count++;
            in_word = 1;
        }
    }

    printf("Word count: %d\n", word_count);

    free(buffer);

    return 0;
}