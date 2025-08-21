//MISTRAL-7B DATASET v1.0 Category: Binary Converter ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <ctype.h>

#define BINARY_MAGIC "shh!B0x"
#define MAX_INPUT_LEN 1024
#define BIN_FILE "binary.bin"

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main(int argc, char **argv) {
    char bin_data[MAX_INPUT_LEN];
    int bin_len, i;
    unsigned char *bin_mem;
    int in_fd;
    FILE *out_fp;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <text file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    in_fd = open(argv[1], O_RDONLY);
    if (in_fd < 0) error("Could not open input file.");

    fgets(bin_data, MAX_INPUT_LEN, stdin);
    bin_len = strlen(bin_data);

    if (bin_len % 2 == 1) {
        fprintf(stderr, "Input must have an even number of characters.\n");
        close(in_fd);
        return EXIT_FAILURE;
    }

    bin_mem = mmap(NULL, (bin_len / 2) * sizeof(unsigned char), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (bin_mem == MAP_FAILED) error("Could not allocate memory for binary data.");

    for (i = 0; i < bin_len; i += 2) {
        sscanf(&bin_data[i], "%2hhx", &bin_mem[i / 2]);
    }

    out_fp = fopen(BIN_FILE, "wb");
    if (out_fp == NULL) error("Could not open output file for writing.");

    fwrite(bin_mem, bin_len / 2, 1, out_fp);

    munmap(bin_mem, (bin_len / 2) * sizeof(unsigned char));
    fclose(out_fp);
    close(in_fd);

    printf("Binary data written to %s.\n", BIN_FILE);

    char cryptic_msg[128] = "The binary genie grants you one wish:\n";
    int cryptic_len = strlen(cryptic_msg);

    for (i = 0; i < bin_len / 2; i++) {
        if (isalnum(bin_mem[i])) {
            cryptic_msg[cryptic_len++] = bin_mem[i];
        }
    }

    cryptic_msg[cryptic_len] = '\0';
    printf("%s\n", cryptic_msg);

    return EXIT_SUCCESS;
}