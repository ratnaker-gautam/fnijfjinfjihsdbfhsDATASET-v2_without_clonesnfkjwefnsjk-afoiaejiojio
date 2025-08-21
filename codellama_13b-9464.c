//Code Llama-13B DATASET v1.0 Category: Log analysis ; Style: surrealist
/*
 * Unique C Log Analysis Example Program
 * In a surrealist style
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOG_FILE "log.txt"

int main(void)
{
    // Declare variables
    FILE *fp;
    char line[256];
    char *token;
    int line_count = 0;
    int error_count = 0;
    int warning_count = 0;
    int debug_count = 0;
    int info_count = 0;

    // Open log file
    fp = fopen(LOG_FILE, "r");
    if (fp == NULL) {
        printf("Error: unable to open log file\n");
        return 1;
    }

    // Read lines from log file
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Tokenize line
        token = strtok(line, " ");
        while (token != NULL) {
            // Check for error
            if (strcmp(token, "ERROR") == 0) {
                error_count++;
            }
            // Check for warning
            else if (strcmp(token, "WARNING") == 0) {
                warning_count++;
            }
            // Check for debug
            else if (strcmp(token, "DEBUG") == 0) {
                debug_count++;
            }
            // Check for info
            else if (strcmp(token, "INFO") == 0) {
                info_count++;
            }
            // Get next token
            token = strtok(NULL, " ");
        }
        // Increment line count
        line_count++;
    }

    // Print summary
    printf("Line count: %d\n", line_count);
    printf("Error count: %d\n", error_count);
    printf("Warning count: %d\n", warning_count);
    printf("Debug count: %d\n", debug_count);
    printf("Info count: %d\n", info_count);

    // Close log file
    fclose(fp);

    return 0;
}