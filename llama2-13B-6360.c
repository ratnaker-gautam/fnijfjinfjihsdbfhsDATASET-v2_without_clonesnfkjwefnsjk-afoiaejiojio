//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LOG_FILES 10

int main(void) {
    // Load log files
    char** log_files = malloc(MAX_LOG_FILES * sizeof(char*));
    for (int i = 0; i < MAX_LOG_FILES; i++) {
        log_files[i] = malloc(1024 * sizeof(char));
        read_log_file(log_files[i], "log%d.txt", i + 1);
    }

    // Analyze logs
    for (int i = 0; i < MAX_LOG_FILES; i++) {
        char* line = strtok(log_files[i], "\n");
        while (line != NULL) {
            // Check for errors
            if (strstr(line, "Error:") != NULL) {
                printf("Error found in log %d: %s\n", i + 1, line);
            }

            // Count occurrences of words
            int count[10];
            for (int j = 0; j < 10; j++) {
                count[j] = 0;
            }
            for (char* word = line; *word != '\0'; word++) {
                if (*word >= 'a' && *word <= 'z') {
                    count[(int)(*word - 'a')]++;
                }
            }

            // Print results
            for (int j = 0; j < 10; j++) {
                if (count[j] > 0) {
                    printf("%d: %c (%d times)\n", i + 1, j + 'a', count[j]);
                }
            }

            // Move to next line
            line = strtok(NULL, "\n");
        }
    }

    // Free memory
    for (int i = 0; i < MAX_LOG_FILES; i++) {
        free(log_files[i]);
    }
    free(log_files);

    return 0;
}

// Read log file
void read_log_file(char* buffer, const char* filename, int line_number) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening log file");
        return;
    }

    char* line = NULL;
    int line_count = 0;
    while (getline(&line, &line_count, file) > 0) {
        // Ignore empty lines
        if (line[0] == '\0') {
            continue;
        }

        // Increment line number
        line_number++;

        // Store line in buffer
        strcat(buffer, line);
        strcat(buffer, "\n");
    }

    fclose(file);
}