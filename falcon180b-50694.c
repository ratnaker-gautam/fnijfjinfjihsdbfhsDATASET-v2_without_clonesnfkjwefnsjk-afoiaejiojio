//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 1024 // Maximum size of the input file
#define CHECKSUM_VALUE 0xAA55 // Value to use for calculating the checksum

typedef struct {
    FILE *file; // Pointer to the input file
    unsigned char buffer[MAX_SIZE]; // Buffer to hold the input data
    int buffer_index; // Index of the next byte to read from the buffer
    unsigned short checksum; // The calculated checksum value
} InputFile;

void init_input_file(InputFile *input_file, FILE *file) {
    input_file->file = file;
    input_file->buffer_index = 0;
    input_file->checksum = CHECKSUM_VALUE;
}

unsigned short calculate_checksum(unsigned char *data, int length) {
    unsigned short checksum = CHECKSUM_VALUE;
    for (int i = 0; i < length; i++) {
        checksum += data[i];
    }
    return checksum;
}

void update_checksum(InputFile *input_file, unsigned char data) {
    input_file->checksum += data;
}

int read_byte(InputFile *input_file) {
    if (input_file->buffer_index >= MAX_SIZE) {
        fprintf(stderr, "Error: Input file is too large\n");
        exit(1);
    }
    unsigned char data = fgetc(input_file->file);
    if (data == EOF) {
        return -1;
    }
    input_file->buffer[input_file->buffer_index++] = data;
    return data;
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        exit(1);
    }
    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open input file\n");
        exit(1);
    }
    InputFile input_file;
    init_input_file(&input_file, file);
    int data;
    while ((data = read_byte(&input_file))!= -1) {
        update_checksum(&input_file, data);
    }
    unsigned short calculated_checksum = calculate_checksum(input_file.buffer, input_file.buffer_index);
    if (calculated_checksum == input_file.checksum) {
        printf("Checksum is valid\n");
    } else {
        printf("Checksum is invalid\n");
    }
    fclose(file);
    return 0;
}