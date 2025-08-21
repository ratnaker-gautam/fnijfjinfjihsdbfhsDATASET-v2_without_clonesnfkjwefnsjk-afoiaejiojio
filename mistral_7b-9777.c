//MISTRAL-7B DATASET v1.0 Category: Data recovery tool ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>

#define BLOCK_SIZE 4096
#define CHECKSUM_SIZE 4

typedef struct {
    uint8_t data[BLOCK_SIZE];
    uint32_t checksum;
} RecoveryBlock;

void checksum_update(uint32_t *checksum, const uint8_t *data, size_t length) {
    for (size_t i = 0; i < length; ++i) {
        *checksum += data[i];
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (!input_file) {
        perror("Error opening input file");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "wb");
    if (!output_file) {
        perror("Error opening output file");
        fclose(input_file);
        return 1;
    }

    size_t bytes_read;
    RecoveryBlock recovery_block;

    while ((bytes_read = fread(recovery_block.data, 1, BLOCK_SIZE, input_file)) > 0) {
        checksum_update(&recovery_block.checksum, recovery_block.data, bytes_read);
        fwrite(&recovery_block, sizeof(recovery_block), 1, output_file);

        if (bytes_read != BLOCK_SIZE) {
            size_t missing_bytes = BLOCK_SIZE - bytes_read;
            memset(recovery_block.data + bytes_read, 0, missing_bytes);
            checksum_update(&recovery_block.checksum, recovery_block.data, BLOCK_SIZE);

            if (fwrite(&recovery_block, sizeof(recovery_block), 1, output_file) != 1) {
                perror("Error writing recovered data to output file");
                fclose(input_file);
                fclose(output_file);
                return 1;
            }
        }
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}