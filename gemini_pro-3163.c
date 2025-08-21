//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <syslog.h>

#define LOG_FILE "/var/log/myapp.log"

int main(int argc, char *argv[]) {
    // Initialize the system logger.
    openlog("myapp", LOG_PID | LOG_NDELAY, LOG_USER);

    // Log a message to the system logger.
    syslog(LOG_INFO, "My application is starting up.");

    // Open the log file.
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }

    // Write a message to the log file.
    fprintf(log_file, "My application is starting up.\n");

    // Close the log file.
    fclose(log_file);

    // Log another message to the system logger.
    syslog(LOG_NOTICE, "My application is running normally.");

    // Sleep for a while.
    sleep(10);

    // Log a warning message to the system logger.
    syslog(LOG_WARNING, "My application is encountering an error.");

    // Write the error to the log file.
    log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }
    fprintf(log_file, "My application is encountering an error.\n");
    fclose(log_file);

    // Log a critical error message to the system logger.
    syslog(LOG_CRIT, "My application is shutting down due to a critical error.");

    // Write the critical error to the log file.
    log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }
    fprintf(log_file, "My application is shutting down due to a critical error.\n");
    fclose(log_file);

    // Close the system logger.
    closelog();

    return EXIT_SUCCESS;
}