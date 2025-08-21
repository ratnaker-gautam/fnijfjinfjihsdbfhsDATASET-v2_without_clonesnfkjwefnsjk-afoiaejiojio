//Code Llama-13B DATASET v1.0 Category: Word Count Tool ; Style: complete
/*
 * C Word Count Tool
 *
 * This program takes a text file as input and counts the number of words in the file.
 *
 * Usage:
 *   word_count <file_name>
 *
 * Example:
 *   word_count sample.txt
 *
 * Output:
 *   The number of words in the file is: 100
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file_name>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        fprintf(stderr, "Error opening file %s\n", argv[1]);
        return 1;
    }

    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    int word_count = 0;

    while ((read = getline(&line, &len, file)) != -1) {
        char *word = strtok(line, " ");
        while (word) {
            word_count++;
            word = strtok(NULL, " ");
        }
    }

    fclose(file);
    free(line);

    printf("The number of words in the file is: %d\n", word_count);

    return 0;
}