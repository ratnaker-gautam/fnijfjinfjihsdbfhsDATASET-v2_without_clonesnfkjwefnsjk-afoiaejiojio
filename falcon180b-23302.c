//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

// Function to calculate the checksum of a buffer
unsigned short calculate_checksum(unsigned char* buffer, int size) {
    unsigned short sum = 0;
    for (int i = 0; i < size; i++) {
        sum += buffer[i];
    }
    return sum;
}

// Function to read a file into a buffer
int read_file(char* filename, unsigned char* buffer) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        return -1;
    }
    fread(buffer, 1, BUFFER_SIZE, file);
    fclose(file);
    return 0;
}

// Function to write the checksum to a file
int write_checksum(char* filename, unsigned short checksum) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        return -1;
    }
    fwrite(&checksum, 1, 2, file);
    fclose(file);
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <filename> <output_checksum_filename>\n", argv[0]);
        return -1;
    }

    unsigned char buffer[BUFFER_SIZE];
    int file_size = read_file(argv[1], buffer);
    if (file_size == -1) {
        printf("Error reading file.\n");
        return -1;
    }

    unsigned short checksum = calculate_checksum(buffer, file_size);

    int checksum_file_size = write_checksum(argv[2], checksum);
    if (checksum_file_size == -1) {
        printf("Error writing checksum to file.\n");
        return -1;
    }

    printf("Checksum calculated and written to file.\n");
    return 0;
}