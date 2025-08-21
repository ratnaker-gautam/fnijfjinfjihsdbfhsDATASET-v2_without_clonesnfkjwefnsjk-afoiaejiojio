//Falcon-180B DATASET v1.0 Category: File handling ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

int main() {
    FILE *input_file = NULL;
    FILE *output_file = NULL;
    char input_filename[MAX_LINE_LENGTH];
    char output_filename[MAX_LINE_LENGTH];
    char line[MAX_LINE_LENGTH];
    int line_count = 0;

    // Prompt user for input filename
    printf("Enter input filename: ");
    fgets(input_filename, MAX_LINE_LENGTH, stdin);
    input_filename[strcspn(input_filename, "\n")] = '\0';

    // Prompt user for output filename
    printf("Enter output filename: ");
    fgets(output_filename, MAX_LINE_LENGTH, stdin);
    output_filename[strcspn(output_filename, "\n")] = '\0';

    // Open input file for reading
    input_file = fopen(input_filename, "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Open output file for writing
    output_file = fopen(output_filename, "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        return 2;
    }

    // Read input file line by line and write to output file
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        line_count++;
        fprintf(output_file, "Line %d: %s", line_count, line);
    }

    // Close input and output files
    fclose(input_file);
    fclose(output_file);

    return 0;
}