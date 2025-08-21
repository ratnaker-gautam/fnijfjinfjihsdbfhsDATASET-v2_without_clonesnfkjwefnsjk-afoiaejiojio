//Falcon2-11B DATASET v1.0 Category: File Encyptor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char* argv[]) {
    // Check if there are enough arguments
    if (argc!= 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    // Open input file for reading
    FILE* in_file = fopen(argv[1], "r");
    if (in_file == NULL) {
        fprintf(stderr, "Could not open input file %s\n", argv[1]);
        return 2;
    }

    // Open output file for writing
    FILE* out_file = fopen(argv[2], "w");
    if (out_file == NULL) {
        fprintf(stderr, "Could not open output file %s\n", argv[2]);
        fclose(in_file);
        return 3;
    }

    // Read file contents into a buffer
    char buffer[1024];
    int bytes_read = fread(buffer, 1, sizeof(buffer), in_file);
    if (bytes_read < 0) {
        fprintf(stderr, "Error reading from input file\n");
        fclose(in_file);
        fclose(out_file);
        return 4;
    }

    // Encrypt contents of buffer using XOR cipher
    for (int i = 0; i < bytes_read; i++) {
        buffer[i] ^= i;
    }

    // Write encrypted contents to output file
    bytes_read = fwrite(buffer, 1, sizeof(buffer), out_file);
    if (bytes_read < 0) {
        fprintf(stderr, "Error writing to output file\n");
        fclose(in_file);
        fclose(out_file);
        return 5;
    }

    // Close files and exit
    fclose(in_file);
    fclose(out_file);
    return 0;
}