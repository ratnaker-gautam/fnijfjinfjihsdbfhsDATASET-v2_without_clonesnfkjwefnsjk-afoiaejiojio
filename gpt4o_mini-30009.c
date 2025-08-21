//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>

#define LOG_FILE "IDS_log.txt"
#define MAX_ALERTS 100
#define MAX_BUFFER 256

typedef struct {
    char timestamp[20];
    char alert_message[MAX_BUFFER];
} Alert;

Alert alerts[MAX_ALERTS];
int alert_count = 0;

// Function to log alerts to a file
void log_alert(const char *message) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Failed to open log file");
        return;
    }

    time_t now;
    time(&now);
    struct tm *local = localtime(&now);
    
    strftime(alerts[alert_count].timestamp, sizeof(alerts[alert_count].timestamp), "%Y-%m-%d %H:%M:%S", local);
    strncpy(alerts[alert_count].alert_message, message, MAX_BUFFER);
    
    fprintf(file, "[%s] %s\n", alerts[alert_count].timestamp, alerts[alert_count].alert_message);
    fclose(file);

    alert_count++;
    if (alert_count >= MAX_ALERTS) {
        alert_count = 0; // Overwrite oldest alert
    }
}

// Function to simulate an intrusion detection
void detect_intrusion(const char *file_path) {
    struct stat file_stat;
    static time_t last_modification_time = 0;

    if (stat(file_path, &file_stat) == -1) {
        perror("Could not get file status");
        return;
    }

    if (file_stat.st_mtime != last_modification_time) {
        last_modification_time = file_stat.st_mtime;
        log_alert("File modified: Intrusion detected!");
        printf("Alert: Intrusion detected on %s\n", file_path);
    }
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file_to_monitor>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *file_to_monitor = argv[1];

    printf("Monitoring file: %s\n", file_to_monitor);
    
    while (1) {
        detect_intrusion(file_to_monitor);
        sleep(5); // Sleep for a while before checking again
    }

    return EXIT_SUCCESS;
}