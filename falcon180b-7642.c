//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024)

typedef struct {
    FILE *fp;
    unsigned long long size;
    unsigned char checksum;
} file_t;

unsigned char calculate_checksum(unsigned char *buffer, int size) {
    unsigned char checksum = 0;
    for (int i = 0; i < size; i++) {
        checksum += buffer[i];
    }
    return checksum;
}

int main(int argc, char **argv) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file_t file;
    file.fp = fopen(argv[1], "rb");
    if (file.fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    fseek(file.fp, 0, SEEK_END);
    file.size = ftell(file.fp);
    if (file.size == 0) {
        printf("File is empty\n");
        fclose(file.fp);
        return 0;
    }

    if (file.size > MAX_FILE_SIZE) {
        printf("File is too large\n");
        fclose(file.fp);
        return 1;
    }

    unsigned char buffer[MAX_FILE_SIZE];
    fseek(file.fp, 0, SEEK_SET);
    int bytes_read = fread(buffer, 1, file.size, file.fp);

    if (bytes_read!= file.size) {
        printf("Error reading file: %s\n", argv[1]);
        fclose(file.fp);
        return 1;
    }

    unsigned char checksum = calculate_checksum(buffer, file.size);
    printf("Checksum: %02X\n", checksum);

    fclose(file.fp);
    return 0;
}