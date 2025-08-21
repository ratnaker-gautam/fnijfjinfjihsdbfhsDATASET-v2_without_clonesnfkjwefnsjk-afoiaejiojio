//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define LOG_FILE "access.log"
#define SUSPICIOUS_KEYWORD "unauthorized"
#define MAX_LINE_LENGTH 256
#define SLEEP_DURATION 5

void log_alert(const char *message) {
    FILE *alert_log = fopen("alert.log", "a");
    if (alert_log != NULL) {
        time_t current_time = time(NULL);
        fprintf(alert_log, "[%s] %s\n", ctime(&current_time), message);
        fclose(alert_log);
    } else {
        perror("Failed to open alert log");
    }
}

void monitor_log_file(const char *filename) {
    char buffer[MAX_LINE_LENGTH];
    FILE *file = fopen(filename, "r");
    
    if (file == NULL) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }

    // Move to the end of the file
    fseek(file, 0, SEEK_END);

    while (1) {
        // Read each line in the file
        if (fgets(buffer, MAX_LINE_LENGTH, file) != NULL) {
            if (strstr(buffer, SUSPICIOUS_KEYWORD) != NULL) {
                log_alert(buffer);
                printf("Alert: Detected suspicious activity - %s", buffer);
            }
        } else {
            usleep(SLEEP_DURATION * 1000000);  // Sleep for a while before checking again
        }
    }

    fclose(file);
}

int main(void) {
    printf("Starting Intrusion Detection System...\n");
    
    // You may want to run this in a separate thread or process in a real application
    monitor_log_file(LOG_FILE);

    return 0;
}