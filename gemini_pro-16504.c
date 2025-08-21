//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

u16 compute_checksum(void *data, size_t len)
{
    u16 checksum = 0;
    u8 *ptr = (u8 *)data;

    while (len--) {
        checksum += *ptr++;
    }

    return checksum;
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (!fp) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    fseek(fp, 0L, SEEK_END);
    size_t len = ftell(fp);
    rewind(fp);

    void *data = malloc(len);
    if (!data) {
        perror("malloc");
        fclose(fp);
        return EXIT_FAILURE;
    }

    if (fread(data, len, 1, fp) != 1) {
        perror("fread");
        fclose(fp);
        free(data);
        return EXIT_FAILURE;
    }

    fclose(fp);

    u16 checksum = compute_checksum(data, len);
    printf("Checksum: 0x%04x\n", checksum);

    free(data);

    return EXIT_SUCCESS;
}