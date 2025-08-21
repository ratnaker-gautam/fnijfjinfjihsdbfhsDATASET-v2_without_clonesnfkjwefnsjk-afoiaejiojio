//MISTRAL-7B DATASET v1.0 Category: Data recovery tool ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#define BLOCK_SIZE 4096
#define MAX_CHKSUM_ERROR 10
#define HEADER_SIZE 512

typedef struct Header {
    uint32_t magic;
    uint32_t version;
    uint64_t file_size;
    uint64_t data_offset;
} Header;

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (!input_file) {
        perror("Error opening file");
        return 1;
    }

    Header header;
    fread(&header, sizeof(Header), 1, input_file);

    if (header.magic != 0xDEADBEEF || header.version != 1) {
        printf("Invalid header\n");
        fclose(input_file);
        return 1;
    }

    struct stat file_stat;
    fstat(fileno(input_file), &file_stat);
    off_t file_size = file_stat.st_size;

    if (header.file_size != file_size || header.data_offset > file_size) {
        printf("Invalid file size or offset\n");
        fclose(input_file);
        return 1;
    }

    uint8_t buffer[BLOCK_SIZE];
    uint32_t chksum = 0;
    int errors = 0;
    size_t bytes_read;

    fseek(input_file, header.data_offset, SEEK_SET);

    while (errors < MAX_CHKSUM_ERROR && fread(buffer, BLOCK_SIZE, 1, input_file) > 0) {
        bytes_read = fread(buffer, BLOCK_SIZE, 1, input_file);
        if (bytes_read != 1) {
            printf("Error reading block: %s\n", strerror(ferror(input_file)));
            errors++;
            continue;
        }

        for (size_t i = 0; i < BLOCK_SIZE; i++) {
            chksum += buffer[i];
        }

        if (chksum > 0xFFFFFFFF) {
            chksum -= 0x100000000;
        }

        fseek(input_file, -BLOCK_SIZE, SEEK_CUR);

        size_t data_size = file_size - header.data_offset;
        if (data_size % BLOCK_SIZE) {
            size_t remaining = BLOCK_SIZE - (data_size % BLOCK_SIZE);
            memset(buffer + data_size % BLOCK_SIZE, 0, remaining);
        }

        fwrite(buffer, BLOCK_SIZE, 1, stdout);

        chksum = 0;
    }

    if (errors >= MAX_CHKSUM_ERROR) {
        printf("Maximum checksum errors reached\n");
    }

    fclose(input_file);

    return 0;
}