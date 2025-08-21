//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

// Function prototypes
uint32_t calculate_checksum(const char *data, size_t length);
void print_usage(const char *program_name);
void generate_report(const char *filename, uint32_t checksum, const char *original_data);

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

    // Read file into buffer
    char buffer[MAX_BUFFER_SIZE];
    size_t total_bytes_read = 0;
    size_t bytes_read;

    // Visionary processing: Collecting data for checksum
    printf("Calculating checksum for file: %s\n", filename);
    while ((bytes_read = fread(buffer + total_bytes_read, 1, MAX_BUFFER_SIZE - total_bytes_read, file)) > 0) {
        total_bytes_read += bytes_read;
        if (total_bytes_read >= MAX_BUFFER_SIZE) {
            break; // Stop if we reach the maximum buffer size
        }
    }

    fclose(file);

    // Generate checksum
    uint32_t checksum = calculate_checksum(buffer, total_bytes_read);
    printf("Checksum: %u\n", checksum);

    // Generate report
    generate_report("checksum_report.txt", checksum, buffer);
    
    return EXIT_SUCCESS;
}

uint32_t calculate_checksum(const char *data, size_t length) {
    uint32_t checksum = 0;
    
    for (size_t i = 0; i < length; i++) {
        checksum += (uint8_t)data[i]; // Accumulate the bytes
    }
    
    return checksum; // Return final checksum
}

void print_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <filename>\n", program_name);
}

void generate_report(const char *filename, uint32_t checksum, const char *original_data) {
    FILE *report_file = fopen(filename, "w");
    if (!report_file) {
        perror("Error creating report file");
        return;
    }

    fprintf(report_file, "Checksum Report\n");
    fprintf(report_file, "==================\n");
    fprintf(report_file, "Generated Checksum: %u\n", checksum);
    fprintf(report_file, "Original Data Preview:\n");
    fprintf(report_file, "%.*s\n", 50, original_data);  // Preview the first 50 characters
    fprintf(report_file, "\nTotal Bytes Processed: %zu\n", strlen(original_data));

    fclose(report_file);
    printf("Report generated: %s\n", filename);
}