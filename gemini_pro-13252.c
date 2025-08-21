//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef uint8_t byte;
typedef uint16_t halfword;
typedef uint32_t word;

// Calculate the checksum of a buffer using the Fletcher-16 algorithm
word fletcher16(const byte *buf, word len) {
    word sum1 = 0xffff, sum2 = 0xffff;
    for (word i = 0; i < len; i++) {
        sum1 = (sum1 + buf[i]) % 0xffff;
        sum2 = (sum2 + sum1) % 0xffff;
    }
    return (sum2 << 8) | sum1;
}

// Calculate the checksum of a file using the Fletcher-16 algorithm
word fletcher16_file(const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (f == NULL) {
        perror("fopen");
        return 0;
    }
    fseek(f, 0, SEEK_END);
    word len = ftell(f);
    rewind(f);
    byte *buf = malloc(len);
    if (buf == NULL) {
        perror("malloc");
        fclose(f);
        return 0;
    }
    fread(buf, 1, len, f);
    fclose(f);
    word checksum = fletcher16(buf, len);
    free(buf);
    return checksum;
}

// Print the checksum of a file using the Fletcher-16 algorithm
void print_fletcher16_file(const char *filename) {
    word checksum = fletcher16_file(filename);
    printf("Checksum of %s: %04x\n", filename, checksum);
}

int main(int argc, char **argv) {
    if (argc == 1) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }
    for (int i = 1; i < argc; i++) {
        print_fletcher16_file(argv[i]);
    }
    return 0;
}