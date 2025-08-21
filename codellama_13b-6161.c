//Code Llama-13B DATASET v1.0 Category: Log analysis ; Style: invasive
/* C Log Analysis Program
 *
 * This program reads a log file and analyzes the data to determine
 * the number of occurrences of each error code.
 *
 * Usage: ./log_analysis logfile
 *
 * Author:
 * Date:
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ERROR_CODES 100

int main(int argc, char **argv) {
    // Check command-line arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: ./log_analysis logfile\n");
        return 1;
    }

    // Open log file
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open log file\n");
        return 1;
    }

    // Initialize variables
    int error_codes[MAX_ERROR_CODES] = {0};
    int num_error_codes = 0;
    char line[MAX_LINE_LENGTH];

    // Read log file line by line
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        // Check for error code
        char *error_code = strstr(line, "ERROR ");
        if (error_code != NULL) {
            // Extract error code
            error_code += 6;
            int code = atoi(error_code);

            // Increment error code count
            error_codes[code]++;
            num_error_codes++;
        }
    }

    // Print error code counts
    printf("Error Code Counts:\n");
    for (int i = 0; i < num_error_codes; i++) {
        printf("%d: %d\n", i, error_codes[i]);
    }

    // Close log file
    fclose(fp);

    return 0;
}