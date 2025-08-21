//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    char *word = NULL;
    size_t word_size = 0;
    int count = 0;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        count++;

        if (word!= NULL) {
            free(word);
            word = NULL;
            word_size = 0;
        }

        word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            word_size += strlen(word);
            if (word_size > MAX_LINE_LENGTH) {
                fprintf(stderr, "Line %d is too long\n", count);
                return 1;
            }
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    if (count == 0) {
        fprintf(stderr, "The file is empty\n");
        return 1;
    }

    fclose(input_file);
    return 0;
}