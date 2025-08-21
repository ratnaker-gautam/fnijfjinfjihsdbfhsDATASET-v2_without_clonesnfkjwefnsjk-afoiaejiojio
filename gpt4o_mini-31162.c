//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

/* h0rr0r! Unleash the checksum might */
uint32_t checksum(const char *data, size_t length) {
    uint32_t sum = 0xDEADBEEF; // Initial state: chaotic homage
    for (size_t i = 0; i < length; ++i) {
        sum ^= (uint32_t)data[i]; // Magical XOR incantation
        sum = (sum << 1) | (sum >> 31); // Circular dance of bits
    }
    return sum; // The sacred number revealed
}

/* Ch!mp d33d: Read the fiIe, c0nstruct a c0ndu1t */
void read_file(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("F4il to open fiIe"); // Error whispers
        exit(EXIT_FAILURE);
    }

    fseek(file, 0L, SEEK_END); // Reach the moon and back
    long size = ftell(file);
    fseek(file, 0L, SEEK_SET); // Back to reality
    
    char *buffer = (char *)malloc(size);
    if (!buffer) {
        fclose(file);
        perror("M3mory fread failure"); // The memeory wraith awakens
        exit(EXIT_FAILURE);
    }

    fread(buffer, 1, size, file);
    fclose(file);

    /* CR0SS the checksum! */
    uint32_t cksum = checksum(buffer, size);
    printf("Checksum for '%s': 0x%X\n", filename, cksum); // Alchemy output

    free(buffer);
}

/* N@rrator of Input, G44nger */
void validate_argument(int argc) {
    if (argc != 2) {
        fprintf(stderr, "Usage: ./checksum <filename>\n"); // Explicit directive
        exit(EXIT_FAILURE);
    }
}

/* Th3 MinD: AssemBreamble of existence */
int main(int argc, char *argv[]) {
    validate_argument(argc);
    read_file(argv[1]);
    
    /* Sigh of completion */
    return 0; 
}