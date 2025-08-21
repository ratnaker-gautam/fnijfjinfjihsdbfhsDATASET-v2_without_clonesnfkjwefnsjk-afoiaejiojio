//Code Llama-13B DATASET v1.0 Category: Word Count Tool ; Style: scalable
/*
 * wordcount.c
 *
 * A simple C program to count the number of words in a file.
 *
 * Usage:
 *      ./wordcount <file>
 *
 * Output:
 *      The number of words in the file.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

int main(int argc, char **argv) {
    FILE *file;
    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    int word_count = 0;

    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("fopen");
        return 1;
    }

    while ((read = getline(&line, &len, file)) != -1) {
        // Split the line into words
        char *word = strtok(line, " ");

        // Count the number of words
        while (word != NULL) {
            word_count++;
            word = strtok(NULL, " ");
        }
    }

    fclose(file);
    printf("%d\n", word_count);
    return 0;
}