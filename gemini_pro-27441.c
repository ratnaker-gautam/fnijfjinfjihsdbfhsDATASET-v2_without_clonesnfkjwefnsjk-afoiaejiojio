//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned short cksum(unsigned char *data, int len) {
    unsigned short sum = 0;
    int i;

    for (i = 0; i < len; i++)
        sum += data[i];

    return sum;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    rewind(fp);

    unsigned char *data = malloc(file_size);
    if (data == NULL) {
        perror("malloc");
        fclose(fp);
        return EXIT_FAILURE;
    }

    if (fread(data, 1, file_size, fp) != file_size) {
        perror("fread");
        free(data);
        fclose(fp);
        return EXIT_FAILURE;
    }

    fclose(fp);

    unsigned short checksum = cksum(data, file_size);
    printf("Checksum: %04x\n", checksum);

    free(data);

    return EXIT_SUCCESS;
}