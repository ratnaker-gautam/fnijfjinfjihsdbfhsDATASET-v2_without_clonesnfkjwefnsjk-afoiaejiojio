//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 64
#define CHECKSUM_SIZE 4

void my_checksum(unsigned char *data, int length, unsigned int *checksum) {
    unsigned int sum = 0;

    for (int i = 0; i < length; i++) {
        sum += data[i];
    }

    *checksum = (sum >> 16) | (sum << 16);
    sum = sum & 0xFFFF;

    *checksum = (*checksum << 8) | sum;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");

    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    unsigned char buffer[BLOCK_SIZE];
    unsigned int checksum = 0;

    while (fread(buffer, sizeof(unsigned char), BLOCK_SIZE, fp) > 0) {
        my_checksum(buffer, BLOCK_SIZE, &checksum);
    }

    fclose(fp);

    printf("Checksum: ");
    for (int i = 0; i < CHECKSUM_SIZE; i++) {
        printf("%.2X", checksum >> (i * 8));
    }
    printf("\n");

    return 0;
}