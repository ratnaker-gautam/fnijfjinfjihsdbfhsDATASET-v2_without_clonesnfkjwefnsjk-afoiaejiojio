//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Calculate the checksum of a string using the Fletcher algorithm.
unsigned short fletcher16(const unsigned char *data, size_t len) {
    unsigned short sum1 = 0xffff;
    unsigned short sum2 = 0xffff;
    size_t i;

    for (i = 0; i < len; i++) {
        sum1 = (sum1 + data[i]) % 65535;
        sum2 = (sum2 + sum1) % 65535;
    }

    return (sum2 << 8) | sum1;
}

// Calculate the checksum of a file using the Fletcher algorithm.
unsigned short fletcher16_file(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("fopen");
        return 0;
    }

    unsigned char buffer[4096];
    size_t bytes_read;
    unsigned short checksum = 0xffff;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        checksum = fletcher16(buffer, bytes_read);
    }

    fclose(file);

    return checksum;
}

// Print a usage message and exit with an error code.
void usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <file>\n", program_name);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        usage(argv[0]);
    }

    unsigned short checksum = fletcher16_file(argv[1]);
    printf("Fletcher-16 checksum: %04x\n", checksum);

    return EXIT_SUCCESS;
}