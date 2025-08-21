//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

#define BUF_SIZE 1024

u16 checksum16(const u8 *data, size_t len)
{
    u16 sum = 0;
    for (size_t i = 0; i < len; i++)
        sum += data[i];
    return sum;
}

u32 checksum32(const u8 *data, size_t len)
{
    u32 sum = 0;
    for (size_t i = 0; i < len; i++)
        sum += data[i];
    return sum;
}

u64 checksum64(const u8 *data, size_t len)
{
    u64 sum = 0;
    for (size_t i = 0; i < len; i++)
        sum += data[i];
    return sum;
}

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *f = fopen(argv[1], "rb");
    if (f == NULL)
    {
        perror("fopen");
        return EXIT_FAILURE;
    }

    u8 buf[BUF_SIZE];
    size_t len;

    while ((len = fread(buf, 1, BUF_SIZE, f)) > 0)
    {
        printf("16-bit checksum: 0x%04x\n", checksum16(buf, len));
        printf("32-bit checksum: 0x%08x\n", checksum32(buf, len));
        printf("64-bit checksum: 0x%016lx\n", checksum64(buf, len));
    }

    fclose(f);

    return EXIT_SUCCESS;
}