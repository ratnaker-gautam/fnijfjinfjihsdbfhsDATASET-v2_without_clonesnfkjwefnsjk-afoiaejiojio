//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LOG_FILE_SIZE 100000

// Structure to store log file stats
typedef struct {
    int num_lines;
    int total_characters;
    int avg_line_length;
    int longest_line;
    int shortest_line;
} log_stats_t;

// Function to open and read the log file
log_stats_t get_log_stats(const char* log_file_name) {
    log_stats_t stats;
    FILE* log_file = fopen(log_file_name, "r");

    if (log_file == NULL) {
        printf("Error: Unable to open log file %s\n", log_file_name);
        return stats;
    }

    // Initialize stats struct
    stats.num_lines = 0;
    stats.total_characters = 0;
    stats.avg_line_length = 0;
    stats.longest_line = 0;
    stats.shortest_line = 0;

    // Read log file line by line
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, log_file) != NULL) {
        // Increment line count and total characters
        stats.num_lines++;
        stats.total_characters += strlen(line);

        // Update avg line length and longest line
        if (stats.avg_line_length == 0 || strlen(line) > stats.longest_line) {
            stats.longest_line = strlen(line);
            stats.avg_line_length = stats.num_lines > 0 ? (float)stats.total_characters / stats.num_lines : 0;
        }

        // Update shortest line
        if (stats.shortest_line == 0 || strlen(line) < stats.shortest_line) {
            stats.shortest_line = strlen(line);
        }
    }

    // Close log file
    fclose(log_file);

    return stats;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Error: Missing log file name\n");
        return 1;
    }

    // Open and read the log file
    log_stats_t stats = get_log_stats(argv[1]);

    // Print stats
    printf("Log File Stats:\n");
    printf("-----------------\n");
    printf("Total lines: %d\n", stats.num_lines);
    printf("Total characters: %d\n", stats.total_characters);
    printf("Avg line length: %f\n", stats.avg_line_length);
    printf("Longest line: %d\n", stats.longest_line);
    printf("Shortest line: %d\n", stats.shortest_line);

    return 0;
}