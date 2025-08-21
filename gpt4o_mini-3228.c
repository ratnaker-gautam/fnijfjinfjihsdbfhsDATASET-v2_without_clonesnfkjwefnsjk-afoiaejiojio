//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define OUTPUT_FILE "checksum_output.txt"

// Function to calculate checksum of a string
unsigned long calculate_checksum(const char *line) {
    unsigned long checksum = 0;
    for (int i = 0; line[i] != '\0'; i++) {
        checksum += (unsigned char)line[i];
    }
    return checksum;
}

void print_usage(const char *program_name) {
    printf("Usage: %s <input_file>\n", program_name);
    printf("This program calculates the checksum for each line in the input file.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    FILE *output_file = fopen(OUTPUT_FILE, "w");
    if (output_file == NULL) {
        perror("Error creating output file");
        fclose(input_file);
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 1;

    fprintf(output_file, "Line Number | Checksum\n");
    fprintf(output_file, "-----------------------\n");

    while (fgets(line, sizeof(line), input_file)) {
        // Remove newline character if it exists
        line[strcspn(line, "\n")] = 0; 

        unsigned long checksum = calculate_checksum(line);
        fprintf(output_file, "%11d | %08lX\n", line_number, checksum);

        printf("Line %d: \"%s\" --> Checksum: %08lX\n", line_number, line, checksum);
        line_number++;
    }

    fclose(input_file);
    fclose(output_file);
    
    printf("Checksum calculations complete! Results saved in '%s'.\n", OUTPUT_FILE);
    return EXIT_SUCCESS;
}