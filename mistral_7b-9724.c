//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024

unsigned int checksum(unsigned char *data, unsigned int len) {
    unsigned int sum = 0;

    for (unsigned int i = 0; i < len; i++) {
        sum += data[i];
    }

    for (unsigned int i = 0; i < (4 - (len % 4)); i++) {
        sum += 0x9B; // padding byte
    }

    sum = (sum >> 16) + (sum & 0xFFFF);
    sum = (sum >> 16) + (sum & 0xFFFF);

    return sum;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");

    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    char buffer[MAX_BUFFER_SIZE];
    unsigned int checksum_data = 0;
    unsigned int file_checksum = 0;

    while (fread(buffer, sizeof(char), MAX_BUFFER_SIZE, file) > 0) {
        checksum_data += checksum(buffer, strlen(buffer));
    }

    fclose(file);

    file_checksum = checksum((unsigned char *) &checksum_data, sizeof(checksum_data));

    if (file_checksum == checksum_data) {
        printf("File checksum is valid.\n");
    } else {
        printf("File checksum is invalid.\n");
    }

    return 0;
}