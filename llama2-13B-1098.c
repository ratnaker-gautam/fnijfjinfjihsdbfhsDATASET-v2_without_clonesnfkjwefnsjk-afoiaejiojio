//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FILE_SIZE 1024 * 1024 * 10

void analyze_log_file(const char* file_name) {
    // Open the log file in read mode
    FILE* file = fopen(file_name, "r");
    if (file == NULL) {
        perror("Error opening log file");
        return;
    }

    // Get the file size
    struct stat file_stats;
    fstat(fileno(file), &file_stats);
    long file_size = file_stats.st_size;

    // Calculate the average line length
    long total_lines = 0;
    long total_chars = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        total_lines++;
        total_chars += strlen(line);
    }
    double avg_line_len = (double)total_chars / total_lines;

    // Print the analysis results
    printf("Log file analysis for %s\n", file_name);
    printf("File size: %ld bytes (%ld KB)\n", file_size, file_size / 1024);
    printf("Average line length: %f characters\n", avg_line_len);

    // Close the file
    fclose(file);
}

int main() {
    // Analyze the log files
    analyze_log_file("example_log.txt");
    analyze_log_file("example_log2.txt");

    return 0;
}