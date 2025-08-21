//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024)

typedef struct {
    FILE *file;
    unsigned char checksum;
} file_t;

unsigned char calculate_checksum(unsigned char *buffer, int size) {
    unsigned char checksum = 0;

    for (int i = 0; i < size; i++) {
        checksum += buffer[i];
    }

    return checksum;
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    file_t input_file;
    input_file.file = fopen(argv[1], "rb");

    if (!input_file.file) {
        printf("Error opening input file.\n");
        return 1;
    }

    fseek(input_file.file, 0, SEEK_END);
    unsigned long int input_file_size = ftell(input_file.file);

    if (input_file_size > MAX_FILE_SIZE) {
        printf("Input file is too large.\n");
        fclose(input_file.file);
        return 1;
    }

    unsigned char *input_buffer = malloc(input_file_size);

    if (!input_buffer) {
        printf("Error allocating memory for input buffer.\n");
        fclose(input_file.file);
        return 1;
    }

    fseek(input_file.file, 0, SEEK_SET);
    fread(input_buffer, input_file_size, 1, input_file.file);
    fclose(input_file.file);

    file_t output_file;
    output_file.file = fopen(argv[2], "wb");

    if (!output_file.file) {
        printf("Error opening output file.\n");
        free(input_buffer);
        return 1;
    }

    unsigned char checksum = calculate_checksum(input_buffer, input_file_size);

    fwrite(&checksum, 1, 1, output_file.file);
    fwrite(input_buffer, input_file_size, 1, output_file.file);

    fclose(output_file.file);
    free(input_buffer);

    printf("Checksum calculated and written to output file.\n");

    return 0;
}