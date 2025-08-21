//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 256
#define LOG_FILE_NAME "logfile.log"

// Function to write a log entry to the log file
void write_log(const char* message) {
    FILE* log_file = fopen(LOG_FILE_NAME, "a");
    if (!log_file) {
        perror("Unable to open log file");
        exit(EXIT_FAILURE);
    }
    
    time_t now = time(NULL);
    struct tm* tm_info = localtime(&now);
    char time_string[26];
    strftime(time_string, sizeof(time_string), "%Y-%m-%d %H:%M:%S", tm_info);

    fprintf(log_file, "[%s] %s\n", time_string, message);
    fclose(log_file);
}

// Function to read and display logs from the log file
void read_logs() {
    FILE* log_file = fopen(LOG_FILE_NAME, "r");
    if (!log_file) {
        perror("Unable to open log file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LOG_SIZE];
    printf("\n--- Log Entries ---\n");
    
    while (fgets(line, sizeof(line), log_file)) {
        printf("%s", line);
    }

    fclose(log_file);
}

// Function to demonstrate the log system in use
void log_example() {
    printf("Starting the happy log example program!\n");
    
    write_log("Application started!");
    write_log("Performing some operations...");
    
    for (int i = 1; i <= 5; i++) {
        char log_message[MAX_LOG_SIZE];
        snprintf(log_message, sizeof(log_message), "Operation %d completed successfully!", i);
        write_log(log_message);
    }
    
    write_log("Application finished successfully!");
    printf("Log entries have been written to %s\n", LOG_FILE_NAME);
}

int main() {
    // Remove previous log file if it exists
    remove(LOG_FILE_NAME);
    
    log_example();
    
    // Read and display logs
    read_logs();

    printf("\nThank you for using the happy log analysis example program!\n");
    return 0;
}