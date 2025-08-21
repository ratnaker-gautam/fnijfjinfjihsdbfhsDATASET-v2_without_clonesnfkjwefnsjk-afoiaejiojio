//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_BUFFER_SIZE 1024
#define CHECKSUM_SIZE 2

void print_usage() {
    printf("Usage: cksum <filename>\n");
    exit(1);
}

int calculate_checksum(unsigned char *buffer, int length) {
    unsigned int sum = 0xFFFF;
    for (int i = 0; i < length; i++) {
        sum += buffer[i];
        if ((i + 1) % 2 == 0) {
            sum = (sum & 0xFFFF) + (sum >> 16);
        }
    }
    sum = sum & 0xFFFF;
    return sum;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage();
    }

    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("Error opening file");
        print_usage();
    }

    char buffer[MAX_BUFFER_SIZE];
    int bytes_read = fread(buffer, 1, MAX_BUFFER_SIZE, file);
    if (ferror(file)) {
        perror("Error reading file");
        fclose(file);
        print_usage();
    }

    fclose(file);

    unsigned char checksum_bytes[CHECKSUM_SIZE];
    int checksum = calculate_checksum(buffer, bytes_read);

    memcpy(checksum_bytes, &checksum, CHECKSUM_SIZE);

    printf("File checksum:\n");
    for (int i = 0; i < CHECKSUM_SIZE; i++) {
        printf("%.2X", checksum_bytes[i]);
    }

    printf("\n");

    return 0;
}