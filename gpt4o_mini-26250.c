//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256

// Function to calculate checksum of a single line
unsigned long calculate_checksum(const char *line) {
    unsigned long checksum = 0;

    while (*line) {
        checksum += (unsigned char)(*line);
        line++;
    }

    return checksum;
}

// Function to process the file and calculate its checksum
void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    unsigned long total_checksum = 0;
    int line_count = 0;

    printf("Calculating checksum for file: %s\n", filename);
    
    while (fgets(line, sizeof(line), file)) {
        total_checksum += calculate_checksum(line);
        line_count++;
    }

    fclose(file);

    printf("Total lines processed: %d\n", line_count);
    printf("Final checksum: %lu\n", total_checksum);
}

// Function to display usage information
void display_usage(const char *program_name) {
    printf("Usage: %s <filename>\n", program_name);
    printf("Calculates and displays the checksum of the specified file.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        display_usage(argv[0]);
        return EXIT_FAILURE;
    }

    process_file(argv[1]);
    return EXIT_SUCCESS;
}