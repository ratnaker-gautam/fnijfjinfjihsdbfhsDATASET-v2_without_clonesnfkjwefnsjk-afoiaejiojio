//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <time.h>

#define ERR_OK                0
#define ERR_BAD_PARAMS         1
#define ERR_FILE_NOT_FOUND    2
#define ERR_FILE_OPEN_FAIL    3
#define ERR_MEM_ALLOC_FAIL    4
#define ERR_NOT_IMPLEMENTED    5
#define ERR_INTERNAL          6

static const char *err_str[] = {
    "Operation completed successfully.",
    "Invalid parameter(s) supplied to function.",
    "Unable to locate specified file.",
    "Unable to open specified file.",
    "Unable to allocate memory.",
    "Function not yet implemented.",
    "Internal error occurred."
};

static uint8_t key[] = {
    0x01, 0x23, 0x45, 0x67, 0x89, 0xab, 0xcd, 0xef,
    0x01, 0x23, 0x45, 0x67, 0x89, 0xab, 0xcd, 0xef
};

static uint64_t xor64(uint64_t a, uint64_t b)
{
    return a ^ b;
}

static int enc_file(const char *file_name)
{
    FILE *fp;
    uint64_t buf[2];
    uint64_t *pbuf;
    size_t bytes_read;
    uint64_t mask;
    int ret = ERR_OK;

    fp = fopen(file_name, "rb+");
    if (!fp) {
        ret = ERR_FILE_OPEN_FAIL;
        goto end;
    }

    while ((bytes_read = fread(buf, sizeof(uint64_t), 2, fp)) == 2) {

        pbuf = buf;
        for (mask = 0x01; mask != 0x1000000000000000; mask <<= 8) {

            *pbuf = xor64(*pbuf, mask);
            *pbuf = xor64(*pbuf, mask << 1);
            *pbuf = xor64(*pbuf, key[mask & 0xf]);
            *pbuf = xor64(*pbuf, *pbuf << 1);
            *pbuf = xor64(*pbuf, *pbuf >> 1);
            *pbuf = xor64(*pbuf, *pbuf << 31);
            *pbuf = xor64(*pbuf, *pbuf >> 31);
            *pbuf = xor64(*pbuf, (*pbuf | mask) ^ mask);

            pbuf++;
        }

        fseek(fp, -((int64_t) bytes_read * (int64_t) sizeof(uint64_t)), SEEK_CUR);
        fwrite(buf, sizeof(uint64_t), bytes_read, fp);
    }

end:
    if (fp)
        fclose(fp);
    return ret;
}

int main(int argc, char **argv)
{
    int i, ret;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file_name> [file_name] ...\n", argv[0]);
        return ERR_BAD_PARAMS;
    }

    for (i = 1; i < argc; i++) {
        ret = enc_file(argv[i]);
        if (ret != ERR_OK) {
            fprintf(stderr, "ERROR: %s\n", err_str[ret]);
            return ret;
        }
    }

    return ERR_OK;
}