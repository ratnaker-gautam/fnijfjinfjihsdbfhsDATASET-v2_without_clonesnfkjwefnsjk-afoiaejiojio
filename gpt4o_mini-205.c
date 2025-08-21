//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* 
   A relaxed C checksum calculator that reads data from a file or inputs directly 
   and computes a simple checksum by summing the ASCII values of characters.
*/

void calculate_checksum(const char *data, unsigned long *checksum) {
    if (data == NULL) {
        printf("No data provided for checksum calculation.\n");
        return;
    }

    *checksum = 0;
    for (size_t i = 0; i < strlen(data); i++) {
        *checksum += (unsigned long)data[i];
    }
}

void read_from_file(const char *filename, char *buffer, size_t size) {
    FILE *file = fopen(filename, "r");

    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    // Read data from file
    size_t bytesRead = fread(buffer, sizeof(char), size - 1, file);
    buffer[bytesRead] = '\0'; // Null-terminate the string
    fclose(file);
}

void interactive_input(char *buffer, size_t size) {
    printf("Enter the data you want to calculate the checksum for:\n");
    fgets(buffer, size, stdin);
    
    // Remove newline character if present
    buffer[strcspn(buffer, "\n")] = 0;
}

int main(int argc, char *argv[]) {
    const size_t BUFFER_SIZE = 1024;
    char data[BUFFER_SIZE];
    unsigned long checksum;

    printf("Welcome to the C Checksum Calculator!\n");

    if (argc == 1) {
        // No filename provided, so do interactive input
        interactive_input(data, BUFFER_SIZE);
    } else if (argc == 2) {
        // Filename provided
        read_from_file(argv[1], data, BUFFER_SIZE);
    } else {
        printf("Usage: %s [filename]\n", argv[0]);
        return EXIT_FAILURE;
    }

    printf("Calculating checksum for: \"%s\"\n", data);
    calculate_checksum(data, &checksum);
    printf("The checksum is: %lu\n", checksum);

    return EXIT_SUCCESS;
}