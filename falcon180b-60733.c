//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1000000
#define BUFFER_SIZE 4096

unsigned char buffer[BUFFER_SIZE];
unsigned char checksum = 0;
unsigned int file_size = 0;

void read_file(const char *filename) {
    FILE *file = fopen(filename, "rb");

    if (file == NULL) {
        printf("Error: Unable to open file %s\n", filename);
        exit(1);
    }

    unsigned int bytes_read = 0;
    while ((bytes_read < MAX_FILE_SIZE) && (fread(buffer, 1, BUFFER_SIZE, file)!= 0)) {
        for (int i = 0; i < BUFFER_SIZE; i++) {
            checksum += buffer[i];
        }
        bytes_read += BUFFER_SIZE;
    }

    file_size = bytes_read;
    fclose(file);
}

void calculate_checksum() {
    unsigned char sum = 0;

    for (int i = 0; i < file_size; i++) {
        sum += buffer[i];
    }

    printf("Checksum: 0x%02X\n", sum);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    read_file(argv[1]);
    calculate_checksum();

    return 0;
}