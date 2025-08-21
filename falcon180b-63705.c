//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1024 * 1024 // 1MB

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char *buffer = malloc(MAX_SIZE);
    if (buffer == NULL) {
        printf("Error allocating memory.\n");
        fclose(fp);
        return 1;
    }

    long file_size = 0;
    fseek(fp, 0, SEEK_END);
    file_size = ftell(fp);
    rewind(fp);

    if (file_size > MAX_SIZE) {
        printf("File is too large.\n");
        fclose(fp);
        free(buffer);
        return 1;
    }

    size_t bytes_read = fread(buffer, 1, file_size, fp);
    if (bytes_read!= file_size) {
        printf("Error reading file.\n");
        fclose(fp);
        free(buffer);
        return 1;
    }

    fclose(fp);

    unsigned char checksum = 0;
    for (int i = 0; i < file_size; i++) {
        checksum += buffer[i];
    }

    printf("Checksum: %02X\n", checksum);

    free(buffer);
    return 0;
}