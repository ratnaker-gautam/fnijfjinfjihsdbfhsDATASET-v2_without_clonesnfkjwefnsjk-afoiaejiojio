//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

// Function to calculate the checksum of a given string
unsigned long calculate_checksum(const char *data) {
    unsigned long checksum = 0;
    while (*data) {
        checksum += (unsigned char)(*data);
        data++;
    }
    return checksum;
}

// Function to read data from a file
char* read_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        return NULL;
    }

    char *buffer = (char *)malloc(MAX_BUFFER_SIZE);
    if (!buffer) {
        perror("Unable to allocate memory");
        fclose(file);
        return NULL;
    }

    size_t bytesRead = fread(buffer, sizeof(char), MAX_BUFFER_SIZE - 1, file);
    buffer[bytesRead] = '\0'; // Null-terminate the string
    fclose(file);

    return buffer;
}

// Function to print hexadecimal representation of the checksum
void print_checksum(unsigned long checksum) {
    printf("Checksum: 0x%08lx\n", checksum);
}

// Main checksum calculator program
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    char *file_content = read_file(filename);

    if (!file_content) {
        return EXIT_FAILURE;
    }

    unsigned long checksum = calculate_checksum(file_content);
    print_checksum(checksum);

    free(file_content);
    return EXIT_SUCCESS;
}