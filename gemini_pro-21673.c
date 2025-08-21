//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "log.txt"

// Log levels
#define LOG_DEBUG 1
#define LOG_INFO 2
#define LOG_WARN 3
#define LOG_ERROR 4

// Log message format
#define LOG_FORMAT "[%s] [%s] %s"

// Log function
void log(int level, const char *file, const char *function, const char *message) {
    // Get the current time
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);

    // Open the log file
    FILE *fp = fopen(LOG_FILE, "a");
    if (fp == NULL) {
        perror("fopen");
        return;
    }

    // Write the log message to the file
    fprintf(fp, LOG_FORMAT, asctime(tm), file, function, message);

    // Close the log file
    fclose(fp);
}

int main() {
    // Log a debug message
    log(LOG_DEBUG, "main", "main", "This is a debug message");

    // Log an info message
    log(LOG_INFO, "main", "main", "This is an info message");

    // Log a warn message
    log(LOG_WARN, "main", "main", "This is a warn message");

    // Log an error message
    log(LOG_ERROR, "main", "main", "This is an error message");

    return 0;
}