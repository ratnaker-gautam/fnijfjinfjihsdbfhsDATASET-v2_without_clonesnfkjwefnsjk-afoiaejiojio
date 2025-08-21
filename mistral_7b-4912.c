//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: immersive
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define BLOCK_SIZE 1024

typedef struct {
    uint32_t total;
    uint32_t sum;
} checksum;

void process_file(FILE *fp, checksum *cs) {
    uint8_t buffer[BLOCK_SIZE];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, BLOCK_SIZE, fp)) > 0) {
        uint32_t block_sum = cs->sum;

        for (size_t i = 0; i < bytes_read; ++i) {
            block_sum += buffer[i];
        }

        cs->sum = block_sum;
        cs->total += bytes_read;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (!fp) {
        perror("Error opening file");
        return 1;
    }

    checksum cs = {0};
    process_file(fp, &cs);
    fclose(fp);

    printf("File '%s' checksum:\n", argv[1]);
    printf("Total bytes read: %u\n", cs.total);
    printf("Checksum: ");
    for (int i = 0; i < 4; ++i) {
        printf("%02X", cs.sum >> (8 * (3 - i)));
    }
    printf("\n");

    return 0;
}