//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_FILE_SIZE 1000000 // Maximum file size in bytes

// Function to calculate the checksum of a file
unsigned int calc_checksum(FILE *fp, unsigned int size) {
    unsigned int checksum = 0;
    unsigned char buf[1024];
    int bytes_read;

    while ((bytes_read = fread(buf, 1, sizeof(buf), fp)) > 0) {
        for (int i = 0; i < bytes_read; i++) {
            checksum += buf[i];
        }
    }

    return checksum;
}

// Function to print the checksum in hex format
void print_checksum(unsigned int checksum) {
    printf("Checksum: %08X\n", checksum);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (!fp) {
        printf("Error: Unable to open file '%s'.\n", argv[1]);
        return 2;
    }

    fseek(fp, 0, SEEK_END);
    unsigned int size = ftell(fp);
    if (size == 0 || size > MAX_FILE_SIZE) {
        printf("Error: Invalid file size.\n");
        fclose(fp);
        return 3;
    }

    rewind(fp);
    unsigned int checksum = calc_checksum(fp, size);

    print_checksum(checksum);

    fclose(fp);
    return 0;
}