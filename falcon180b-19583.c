//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000000

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char *buffer = malloc(MAX_SIZE);
    if (buffer == NULL) {
        printf("Error allocating memory.\n");
        fclose(fp);
        return 1;
    }

    size_t bytes_read = 0;
    while ((bytes_read = fread(buffer + bytes_read, 1, MAX_SIZE - bytes_read, fp)) > 0) {
        if (bytes_read + MAX_SIZE - 1 >= MAX_SIZE) {
            printf("File too large.\n");
            free(buffer);
            fclose(fp);
            return 1;
        }
    }

    if (ferror(fp)) {
        printf("Error reading file.\n");
        free(buffer);
        fclose(fp);
        return 1;
    }

    fclose(fp);

    unsigned int checksum = 0;
    for (size_t i = 0; i < bytes_read; i++) {
        checksum += buffer[i];
    }

    printf("Checksum: %08X\n", checksum);

    free(buffer);
    return 0;
}