//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned short calculate_checksum(const char *data, size_t length) {
    unsigned short checksum = 0;
    
    for (size_t i = 0; i < length; ++i) {
        checksum += (unsigned short)(data[i]);
    }
    
    return ~checksum; // Return one's complement of the sum
}

void print_usage(const char *program_name) {
    printf("Usage: %s <input_file>\n", program_name);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    fseek(file, 0, SEEK_END);
    long file_length = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *data = (char *)malloc(file_length);
    if (!data) {
        perror("Error allocating memory");
        fclose(file);
        return EXIT_FAILURE;
    }

    size_t bytes_read = fread(data, 1, file_length, file);
    if (bytes_read != file_length) {
        perror("Error reading file");
        free(data);
        fclose(file);
        return EXIT_FAILURE;
    }

    unsigned short checksum = calculate_checksum(data, bytes_read);
    printf("The checksum of the file '%s' is: 0x%04X\n", filename, checksum);

    free(data);
    fclose(file);
    
    return EXIT_SUCCESS;
}