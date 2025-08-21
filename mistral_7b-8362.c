//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "input.txt"
#define CHECKSUM_FILE "checksum.bin"

typedef struct {
    char line[1024];
    unsigned int checksum;
} LineData;

void calculate_checksum(unsigned char *data, size_t length, unsigned int *checksum) {
    for (size_t i = 0; i < length; i++) {
        *checksum += data[i];
    }
}

int main() {
    FILE *input_file = fopen(FILE_NAME, "r");
    if (input_file == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    FILE *checksum_file = fopen(CHECKSUM_FILE, "wb");
    if (checksum_file == NULL) {
        perror("Error opening checksum file");
        fclose(input_file);
        return EXIT_FAILURE;
    }

    LineData line_data;
    while (fgets(line_data.line, sizeof(line_data.line), input_file)) {
        size_t length = strlen(line_data.line);
        unsigned char line_buffer[length];
        memcpy(line_buffer, line_data.line, length);

        unsigned int checksum = 0;
        calculate_checksum(line_buffer, length, &checksum);

        fwrite(&checksum, sizeof(checksum), 1, checksum_file);
    }

    fclose(input_file);
    fclose(checksum_file);

    printf("Checksum file generated successfully.\n");

    return EXIT_SUCCESS;
}