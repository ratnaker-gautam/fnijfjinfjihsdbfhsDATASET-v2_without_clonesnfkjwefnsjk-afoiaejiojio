//Code Llama-13B DATASET v1.0 Category: File Backup System ; Style: careful
/*
 * File Backup System
 * -----------------
 *
 * This program takes a file as input and creates a copy of it
 * in a different location. It also creates a log file to keep
 * track of the backups.
 *
 * Usage:
 *  ./file_backup <input_file> <output_file> <log_file>
 *
 * Example:
 *  ./file_backup myfile.txt myfile_backup.txt myfile.log
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILENAME_SIZE 1024

int main(int argc, char *argv[]) {
    // Check the number of arguments
    if (argc != 4) {
        printf("Usage: %s <input_file> <output_file> <log_file>\n", argv[0]);
        return 1;
    }

    // Get the input and output file names
    char *input_file = argv[1];
    char *output_file = argv[2];
    char *log_file = argv[3];

    // Open the input file
    FILE *input = fopen(input_file, "r");
    if (input == NULL) {
        printf("Error opening input file: %s\n", input_file);
        return 1;
    }

    // Open the output file
    FILE *output = fopen(output_file, "w");
    if (output == NULL) {
        printf("Error opening output file: %s\n", output_file);
        fclose(input);
        return 1;
    }

    // Open the log file
    FILE *log = fopen(log_file, "w");
    if (log == NULL) {
        printf("Error opening log file: %s\n", log_file);
        fclose(input);
        fclose(output);
        return 1;
    }

    // Read from the input file and write to the output file
    char buffer[MAX_FILENAME_SIZE];
    while (fgets(buffer, MAX_FILENAME_SIZE, input) != NULL) {
        fputs(buffer, output);
    }

    // Close the files
    fclose(input);
    fclose(output);

    // Get the current time
    time_t now = time(NULL);
    char *time_string = ctime(&now);

    // Write to the log file
    fprintf(log, "Backup created at %s\n", time_string);

    // Close the log file
    fclose(log);

    return 0;
}