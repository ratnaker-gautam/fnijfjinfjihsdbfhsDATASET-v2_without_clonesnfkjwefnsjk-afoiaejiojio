//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256

// Function prototypes
void handle_error(const char *message);
void process_file(const char *input_filename, const char *output_filename);

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *input_filename = argv[1];
    const char *output_filename = argv[2];

    // Process the provided file
    process_file(input_filename, output_filename);

    return EXIT_SUCCESS;
}

void handle_error(const char *message) {
    perror(message); // Print the error message
    exit(EXIT_FAILURE); // Exit the program with failure status
}

void process_file(const char *input_filename, const char *output_filename) {
    FILE *input_file = fopen(input_filename, "r");
    if (!input_file) {
        handle_error("Error opening input file");
    }

    FILE *output_file = fopen(output_filename, "w");
    if (!output_file) {
        fclose(input_file);
        handle_error("Error opening output file");
    }

    char line[MAX_LINE_LENGTH];
    int line_count = 0;

    // Read lines from input file and write them to the output file
    while (fgets(line, sizeof(line), input_file)) {
        line_count++;
        // Simulate some processing on the line
        size_t length = strlen(line);
        
        // Remove newline character if present
        if (length > 0 && line[length - 1] == '\n') {
            line[length - 1] = '\0';
        }

        // Write to output file
        if (fprintf(output_file, "Processed Line %d: %s\n", line_count, line) < 0) {
            fclose(input_file);
            fclose(output_file);
            handle_error("Error writing to output file");
        }
    }

    if (ferror(input_file)) {
        fclose(input_file);
        fclose(output_file);
        handle_error("Error reading from input file");
    }

    // Close the files
    if (fclose(input_file) != 0) {
        handle_error("Error closing input file");
    }

    if (fclose(output_file) != 0) {
        handle_error("Error closing output file");
    }

    printf("Processing complete. %d lines processed.\n", line_count);
}