//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the checksum
unsigned long calculate_checksum(const unsigned char *data, size_t length) {
    unsigned long checksum = 0;
    for (size_t i = 0; i < length; i++) {
        checksum += data[i];
    }
    // Return the checksum mod 256 to keep it in one byte range
    return checksum % 256;
}

// Function to read a file and return its contents
unsigned char *read_file(const char *filename, size_t *out_length) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    fseek(file, 0, SEEK_SET);

    unsigned char *data = (unsigned char *)malloc(length);
    if (!data) {
        perror("Error allocating memory");
        fclose(file);
        return NULL;
    }

    fread(data, 1, length, file);
    fclose(file);

    *out_length = length;
    return data;
}

// Function to write the checksum to a file
void write_checksum_to_file(const char *output_file, unsigned long checksum) {
    FILE *file = fopen(output_file, "w");
    if (!file) {
        perror("Error opening output file");
        return;
    }
    fprintf(file, "Checksum: %lu\n", checksum);
    fclose(file);
}

// Function to display usage of the program
void display_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <input_file> <output_file>\n", program_name);
}

int main(int argc, char *argv[]) {
    // Ensure correct usage
    if (argc != 3) {
        display_usage(argv[0]);
        return EXIT_FAILURE;
    }

    const char *input_file = argv[1];
    const char *output_file = argv[2];

    size_t data_length;
    unsigned char *data = read_file(input_file, &data_length);
    if (!data) {
        return EXIT_FAILURE; // Memory allocation failure or file read error
    }

    unsigned long checksum = calculate_checksum(data, data_length);
    write_checksum_to_file(output_file, checksum);

    // Free memory
    free(data);

    printf("Checksum calculated and written to %s\n", output_file);

    return EXIT_SUCCESS;
}