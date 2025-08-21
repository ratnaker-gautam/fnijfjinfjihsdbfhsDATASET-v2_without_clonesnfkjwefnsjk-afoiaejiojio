//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 1024

void checksum(unsigned short *buf, int len) {
    unsigned short sum = 0;
    for (int i = 0; i < len; i++) {
        sum += buf[i];
    }

    for (int i = 0; i < 2 - (len % 2); i++) {
        sum += 0xFFFF;
    }

    printf("Checksum: 0x%x\n", sum);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (!fp) {
        perror("Error opening file");
        return 1;
    }

    char buf[BUF_SIZE];
    size_t bytes_read;
    unsigned short checksum_buf[BUF_SIZE / sizeof(unsigned short)];

    while ((bytes_read = fread(buf, sizeof(char), BUF_SIZE, fp))) {
        for (int i = 0; i < bytes_read; i++) {
            checksum_buf[i / sizeof(unsigned short)] += buf[i];
        }
    }

    if (feof(fp)) {
        if (ferror(fp)) {
            perror("Error reading file");
            fclose(fp);
            return 1;
        }
    } else {
        fprintf(stderr, "Unexpected end of file\n");
        fclose(fp);
        return 1;
    }

    fclose(fp);
    checksum(checksum_buf, bytes_read / sizeof(unsigned short));

    return 0;
}