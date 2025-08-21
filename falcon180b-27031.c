//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECKSUM_LENGTH 8

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    char *data = (char *) malloc(file_size);
    if (data == NULL) {
        printf("Error allocating memory.\n");
        fclose(file);
        return 1;
    }

    size_t bytes_read = fread(data, 1, file_size, file);
    if (bytes_read!= file_size) {
        printf("Error reading file.\n");
        free(data);
        fclose(file);
        return 1;
    }

    fclose(file);

    unsigned char checksum[CHECKSUM_LENGTH];
    memset(checksum, 0, CHECKSUM_LENGTH);

    for (int i = 0; i < file_size; i++) {
        checksum[i % CHECKSUM_LENGTH] ^= data[i];
    }

    printf("Checksum: ");
    for (int i = 0; i < CHECKSUM_LENGTH; i++) {
        printf("%02X ", checksum[i]);
    }
    printf("\n");

    free(data);
    return 0;
}