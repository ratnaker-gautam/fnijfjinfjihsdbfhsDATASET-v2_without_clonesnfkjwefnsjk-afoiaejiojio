//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_FILE_SIZE 1000000
#define BUFFER_SIZE 1024
#define SUM_SIZE 4
#define CHECKSUM_VALUE 0x12345678

unsigned int checksum(unsigned char *buffer, size_t size) {
    unsigned int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += buffer[i];
    }
    return sum;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 2;
    }

    size_t file_size = 0;
    unsigned char *buffer = NULL;
    fseek(file, 0, SEEK_END);
    file_size = ftell(file);
    if (file_size > MAX_FILE_SIZE) {
        printf("Error: file is too large\n");
        fclose(file);
        return 3;
    }

    buffer = malloc(file_size);
    if (buffer == NULL) {
        printf("Error: could not allocate memory\n");
        fclose(file);
        return 4;
    }

    fseek(file, 0, SEEK_SET);
    size_t bytes_read = fread(buffer, 1, file_size, file);
    if (bytes_read!= file_size) {
        printf("Error: could not read file\n");
        free(buffer);
        fclose(file);
        return 5;
    }

    unsigned int calculated_checksum = checksum(buffer, file_size);
    unsigned int file_checksum = 0;
    fseek(file, 0, SEEK_SET);
    bytes_read = fread(&file_checksum, SEEK_SET, BUFFER_SIZE, file);
    if (bytes_read!= BUFFER_SIZE) {
        printf("Error: could not read file\n");
        free(buffer);
        fclose(file);
        return 6;
    }

    if (calculated_checksum == file_checksum) {
        printf("Checksum match: %08X\n", calculated_checksum);
    } else {
        printf("Checksum mismatch: expected %08X, got %08X\n", CHECKSUM_VALUE, file_checksum);
    }

    free(buffer);
    fclose(file);
    return 0;
}