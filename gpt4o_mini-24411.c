//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define LOG_FILE "/var/log/auth.log" // Path to the log file
#define TEMP_FILE "temp_log.txt"     // Temporary file for processing

// Function to check for unauthorized access attempts
void monitor_log_file() {
    FILE *logFile;
    FILE *tempFile;
    char line[256];
    time_t currentTime;
    struct tm *localTime;
    char timestamp[100];

    // Open the log file
    logFile = fopen(LOG_FILE, "r");
    if (logFile == NULL) {
        perror("Error opening log file");
        return;
    }

    // Open a temporary file for writing
    tempFile = fopen(TEMP_FILE, "w");
    if (tempFile == NULL) {
        perror("Error opening temporary file");
        fclose(logFile);
        return;
    }

    // Read the log file line by line
    while (fgets(line, sizeof(line), logFile) != NULL) {
        // Check for unauthorized access attempt patterns
        if (strstr(line, "Failed password") != NULL || strstr(line, "root login failed") != NULL) {
            // Log the unauthorized access attempt
            time(&currentTime);
            localTime = localtime(&currentTime);
            strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localTime);
            fprintf(tempFile, "[ALERT] %s - %s", timestamp, line);
            printf("[ALERT] Unauthorized access detected: %s", line);
        }
        // Write the line to the temp file for further processing
        fprintf(tempFile, "%s", line);
    }

    // Close the files
    fclose(logFile);
    fclose(tempFile);

    // Replace the original log file with the temporary file
    remove(LOG_FILE);
    rename(TEMP_FILE, LOG_FILE);
}

// Main function to run the intrusion detection system
int main() {
    printf("Starting Intrusion Detection System...\n");

    while (1) {
        monitor_log_file();
        
        // Delay before checking the log file again (e.g., check every 10 seconds)
        sleep(10);
    }

    return 0;
}