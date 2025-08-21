//MISTRAL-7B DATASET v1.0 Category: Checksum Calculator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUF_SIZE 1024

void checksum(unsigned short *buf, int len) {
    unsigned short sum = 0;
    for (int i = 0; i < len; i += 2) {
        sum += ntohs(*(unsigned short *) &buf[i]);
    }
    sum = (sum >> 16) + (sum & 0xffff);
    sum = (sum & 0xffff) + (sum >> 16);
    sum = ~sum;
    return;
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

    char buffer[BUF_SIZE];
    int bytes_read;
    unsigned short checksum_buf[BUF_SIZE / 2];
    unsigned short checksum = 0;

    while ((bytes_read = fread(buffer, 1, BUF_SIZE, fp))) {
        int i = 0;
        while (i < bytes_read) {
            checksum_buf[i / 2] = *(unsigned short *) &buffer[i];
            i += 2;
        }
        checksum += ~checksum & checksum_buf[bytes_read / 2];
    }

    fclose(fp);

    printf("File checksum: %#x\n", checksum);

    return 0;
}