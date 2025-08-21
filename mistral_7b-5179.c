//MISTRAL-7B DATASET v1.0 Category: System administration ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 4096

int main(int argc, char *argv[]) {
    FILE *input_file = NULL;
    FILE *output_file = NULL;
    char line[MAX_LINE_LENGTH] = {0};
    char *input_filename = NULL;
    char *output_filename = NULL;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    input_filename = argv[1];
    output_filename = argv[2];

    input_file = fopen(input_filename, "r");
    output_file = fopen(output_filename, "w");

    if (input_file == NULL || output_file == NULL) {
        perror("Error opening files");
        if (input_file) fclose(input_file);
        if (output_file) fclose(output_file);
        return EXIT_FAILURE;
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file) != NULL) {
        size_t len = strlen(line);
        char *start = line;

        // Check if line starts with "Access-Control-Allow-Origin:".
        if (len > strlen("Access-Control-Allow-Origin:") &&
            strncmp(line, "Access-Control-Allow-Origin:", strlen("Access-Control-Allow-Origin:")) == 0) {
            // Replace the value of the line with "Access-Control-Allow-Origin: Localhost".
            strcpy(start, "Access-Control-Allow-Origin: Localhost");
        }

        // Write each line to the output file.
        fputs(line, output_file);
    }

    // Close the input and output files after the loop is completed.
    fclose(input_file);
    fclose(output_file);

    return EXIT_SUCCESS;
}