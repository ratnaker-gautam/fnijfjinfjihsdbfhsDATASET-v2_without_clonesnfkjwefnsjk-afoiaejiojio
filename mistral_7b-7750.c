//MISTRAL-7B DATASET v1.0 Category: Data recovery tool ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 1024
#define MAGIC_NUMBER 0xDEADBEEF

int main(int argc, char *argv[]) {
    FILE *input_file = NULL;
    FILE *output_file = NULL;
    char buffer[BUF_SIZE];
    int read_bytes;

    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        perror("Error opening input file");
        return 1;
    }

    output_file = fopen(argv[2], "wb");
    if (output_file == NULL) {
        perror("Error opening output file");
        fclose(input_file);
        return 1;
    }

    while ((read_bytes = fread(buffer, 1, BUF_SIZE, input_file)) > 0) {
        if (buffer[0] != MAGIC_NUMBER) {
            continue;
        }

        fwrite(buffer, 1, read_bytes, output_file);
    }

    if (feof(input_file)) {
        printf("Input file read completely.\n");
    } else {
        perror("Error reading input file");
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}