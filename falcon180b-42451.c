//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATA_LENGTH 1024 // Maximum length of data that can be checksummed
#define CHECKSUM_LENGTH 4 // Length of the checksum in bytes

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "rb");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char data[MAX_DATA_LENGTH];
    size_t data_length = 0;

    // Read data from file
    while ((data_length < MAX_DATA_LENGTH) && (fread(data + data_length, 1, MAX_DATA_LENGTH - data_length, file) > 0)) {
        data_length += fread(data + data_length, 1, MAX_DATA_LENGTH - data_length, file);
    }

    fclose(file);

    // Calculate checksum
    unsigned char checksum[CHECKSUM_LENGTH];
    checksum[0] = 0;
    checksum[1] = 0;
    checksum[2] = 0;
    checksum[3] = 0;

    for (int i = 0; i < data_length; i++) {
        checksum[0] += data[i];
        checksum[1] += checksum[0];
        checksum[2] += checksum[1];
        checksum[3] += checksum[2];
    }

    // Print checksum
    printf("Checksum: ");
    for (int i = 0; i < CHECKSUM_LENGTH; i++) {
        printf("%02X ", checksum[i]);
    }
    printf("\n");

    return 0;
}