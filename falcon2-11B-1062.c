//Falcon2-11B DATASET v1.0 Category: Log analysis ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    // Check for correct usage
    if (argc!= 3) {
        fprintf(stderr, "Usage: %s <log_file> <output_file>\n", argv[0]);
        return 1;
    }

    // Open log file for reading
    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        fprintf(stderr, "Error opening log file\n");
        return 1;
    }

    // Open output file for writing
    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        fprintf(stderr, "Error opening output file\n");
        fclose(log_file);
        return 1;
    }

    // Count lines in log file
    size_t num_lines = 0;
    fseek(log_file, 0, SEEK_END);
    num_lines = ftell(log_file);
    rewind(log_file);

    // Print log file statistics
    fprintf(output_file, "Log file analysis\n");
    fprintf(output_file, "--------------------------------------------\n");
    fprintf(output_file, "File: %s\n", argv[1]);
    fprintf(output_file, "Lines: %zu\n", num_lines);
    fprintf(output_file, "--------------------------------------------\n");

    // Read log file line by line
    char line[256];
    while (fgets(line, sizeof(line), log_file)!= NULL) {
        // Ignore blank lines
        if (strlen(line) == 0) {
            continue;
        }

        // Print each line to output file
        fprintf(output_file, "%s\n", line);
    }

    // Close log and output files
    fclose(log_file);
    fclose(output_file);

    return 0;
}