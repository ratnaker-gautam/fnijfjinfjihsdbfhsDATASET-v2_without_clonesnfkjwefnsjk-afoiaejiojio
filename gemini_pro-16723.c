//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: mind-bending
#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t s8;
typedef int16_t s16;
typedef int32_t s32;
typedef int64_t s64;

#define PI 3.14159265358979323846
#define E 2.71828182845904523536

u32 checksum(const void* data, size_t len) {
    u32 sum = 0;
    const u8* p = (const u8*)data;
    while (len--) {
        sum += *p++;
        sum = (sum << 1) | (sum >> 31);
    }
    return sum;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE* fp = fopen(argv[1], "rb");
    if (!fp) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    fseek(fp, 0, SEEK_END);
    size_t len = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    void* data = malloc(len);
    if (!data) {
        perror("malloc");
        fclose(fp);
        return EXIT_FAILURE;
    }

    if (fread(data, 1, len, fp) != len) {
        perror("fread");
        free(data);
        fclose(fp);
        return EXIT_FAILURE;
    }

    fclose(fp);

    u32 sum = checksum(data, len);
    free(data);

    printf("Checksum: %08x\n", sum);
    return EXIT_SUCCESS;
}