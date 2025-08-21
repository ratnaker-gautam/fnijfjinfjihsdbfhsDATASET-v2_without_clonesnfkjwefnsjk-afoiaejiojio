//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 256

// Function to calculate the checksum of a given string
unsigned int calculate_checksum(const char *input) {
    unsigned int checksum = 0;
    while (*input) {
        checksum += (unsigned char)(*input);
        input++;
    }
    return checksum;
}

// Function to read a string from a file
char* read_string_from_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return NULL;
    }

    char *buffer = malloc(MAX_STRING_LENGTH);
    if (!buffer) {
        perror("Error allocating memory");
        fclose(file);
        return NULL;
    }

    if (fgets(buffer, MAX_STRING_LENGTH, file) == NULL) {
        perror("Error reading from file");
        free(buffer);
        fclose(file);
        return NULL;
    }

    // Remove newline character, if present
    buffer[strcspn(buffer, "\n")] = 0;

    fclose(file);
    return buffer;
}

// Function to write the checksum result to a file
void write_checksum_to_file(const char *filename, unsigned int checksum) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Error opening file");
        return;
    }

    fprintf(file, "Checksum: %u\n", checksum);
    fclose(file);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *input_file = argv[1];
    const char *output_file = argv[2];

    // Read input string from the specified file
    char *input_string = read_string_from_file(input_file);
    if (!input_string) {
        return EXIT_FAILURE;
    }

    // Calculate the checksum
    unsigned int checksum = calculate_checksum(input_string);

    // Write the checksum to the specified output file
    write_checksum_to_file(output_file, checksum);

    // Display the results
    printf("Input String: %s\n", input_string);
    printf("Calculated Checksum: %u\n", checksum);

    // Clean up memory
    free(input_string);

    return EXIT_SUCCESS;
}