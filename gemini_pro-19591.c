//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

// Define the configuration options
#define LOG_FILE_PATH "logs.txt"
#define REGEX_PATTERN "[0-9]{4}-[0-9]{2}-[0-9]{2} [0-9]{2}:[0-9]{2}:[0-9]{2} \\[INFO\\]"

// Declare the main function
int main() {
    // Open the log file for reading
    FILE *logFile = fopen(LOG_FILE_PATH, "r");
    if (logFile == NULL) {
        fprintf(stderr, "Error opening log file: %s\n", LOG_FILE_PATH);
        return EXIT_FAILURE;
    }

    // Compile the regular expression
    regex_t regex;
    if (regcomp(&regex, REGEX_PATTERN, REG_EXTENDED) != 0) {
        fprintf(stderr, "Error compiling regular expression: %s\n", REGEX_PATTERN);
        return EXIT_FAILURE;
    }

    // Read each line of the log file
    char line[1024];
    while (fgets(line, sizeof(line), logFile) != NULL) {
        // Match the line against the regular expression
        regmatch_t matches[2];
        if (regexec(&regex, line, 2, matches, 0) == 0) {
            // Get the timestamp from the match
            char timestamp[21];
            strncpy(timestamp, line + matches[0].rm_so, matches[0].rm_eo - matches[0].rm_so);
            timestamp[matches[0].rm_eo - matches[0].rm_so] = '\0';

            // Get the message from the match
            char message[1024 - (matches[0].rm_eo - matches[0].rm_so)];
            strncpy(message, line + matches[0].rm_eo, sizeof(message));

            // Print the timestamp and message
            printf("%s %s\n", timestamp, message);
        }
    }

    // Free the compiled regular expression
    regfree(&regex);

    // Close the log file
    fclose(logFile);

    return EXIT_SUCCESS;
}