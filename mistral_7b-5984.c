//MISTRAL-7B DATASET v1.0 Category: Data recovery tool ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define BUF_SIZE 1024

typedef struct {
    unsigned char data[BUF_SIZE];
    unsigned int checksum;
} chunk_t;

void calculate_checksum(unsigned char *data, int size, unsigned int *checksum) {
    *checksum = 0;
    for (int i = 0; i < size; i++) {
        *checksum = (*checksum ^ data[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        perror("Error opening input file");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "wb");
    if (output_file == NULL) {
        perror("Error opening output file");
        fclose(input_file);
        return 1;
    }

    chunk_t chunk;
    int bytes_read;

    while ((bytes_read = fread(chunk.data, 1, BUF_SIZE, input_file)) > 0) {
        calculate_checksum(chunk.data, bytes_read, &chunk.checksum);
        fwrite(&chunk, sizeof(chunk_t), 1, output_file);
    }

    if (feof(input_file)) {
        printf("Successfully recovered %s\n", argv[1]);
    } else {
        perror("Error reading input file");
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}