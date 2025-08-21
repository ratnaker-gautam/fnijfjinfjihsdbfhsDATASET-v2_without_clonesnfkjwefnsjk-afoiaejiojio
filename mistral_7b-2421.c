//MISTRAL-7B DATASET v1.0 Category: Hexadecimal Converter ; Style: mind-bending
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <ctype.h>

#define HEX_CHAR_SIZE 2
#define HEX_DIGITS "0123456789ABCDEF"
#define BUF_SIZE 1024

typedef struct HexFile {
    uint8_t data[BUF_SIZE];
    size_t len;
} HexFile;

HexFile hex_file_open(const char *filename) {
    int fd;
    HexFile file;
    char line[BUF_SIZE];
    char *start, *end;
    size_t addr, len;

    fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    mmap(&file.data, BUF_SIZE, PROT_READ, MAP_PRIVATE, fd, 0);
    close(fd);

    file.len = 0;

    while (fgets(line, BUF_SIZE, stdin) != NULL) {
        start = line;

        if (strncmp(start, ":::", HEX_CHAR_SIZE * 3) != 0) {
            continue;
        }

        start += HEX_CHAR_SIZE * 3;

        addr = strtoul(start, &end, 16);
        len = (size_t)(end - start);

        if (len % 2) {
            len++;
            file.data[file.len++] = *end;
        }

        if (file.len + len > BUF_SIZE) {
            fprintf(stderr, "File size too large\n");
            exit(EXIT_FAILURE);
        }

        memcpy(file.data + file.len, start, len);
        file.len += len;
    }

    return file;
}

void hex_file_close(HexFile *file) {
    munmap(file->data, BUF_SIZE);
}

void print_hex(const uint8_t *data, size_t len) {
    size_t i;
    for (i = 0; i < len; i++) {
        printf("%s%02X%s", i == 0 ? "": " ", data[i], i == len - 1 ? "\n" : " ");
    }
}

int main(int argc, char **argv) {
    HexFile file;

    if (argc != 2) {
        printf("Usage: %s <hex file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    file = hex_file_open(argv[1]);
    print_hex(file.data, file.len);
    hex_file_close(&file);

    return EXIT_SUCCESS;
}