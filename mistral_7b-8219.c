//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 1024

// Function to calculate checksum using Adler-32 algorithm
unsigned long checksum(unsigned char *data, unsigned int len) {
    unsigned long s1 = 1, s2 = 0;
    int i;

    for(i = 0; i < len; i++) {
        s1 = (s1 + data[i]) % 65521;
        s2 = (s2 + s1) % 65521;
    }

    return (s2 << 16 | s1);
}

int main(int argc, char *argv[]) {
    unsigned char buffer[BUF_SIZE];
    unsigned int bytes_read;
    FILE *fp;
    unsigned long checksum_value;

    if(argc != 2) {
        printf("Arrr, ye be needin' a file, matey! Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "rb");
    if(fp == NULL) {
        perror("Arrr, could not open file!");
        return 1;
    }

    while((bytes_read = fread(buffer, 1, BUF_SIZE, fp)) > 0) {
        checksum_value = checksum(buffer, bytes_read);
        printf("Arrr, current checksum: 0x%lx\n", checksum_value);
    }

    if(feof(fp)) {
        printf("Arrr, all data readed from the file, matey!\n");
    } else {
        perror("Arrr, error while readin' the file!");
        fclose(fp);
        return 1;
    }

    fclose(fp);

    printf("Arrr, final checksum: 0x%lx\n", checksum_value);

    return 0;
}