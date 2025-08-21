//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>

#define MAX_LOG_ENTRIES 1024
#define MAX_FILENAME_LENGTH 256
#define THRESHOLD_LOGIN_ATTEMPTS 5

typedef struct {
    char timestamp[20];
    char username[50];
    char action[50];
} LogEntry;

LogEntry log_entries[MAX_LOG_ENTRIES];
int log_count = 0;

void log_event(const char *username, const char *action) {
    if (log_count < MAX_LOG_ENTRIES) {
        snprintf(log_entries[log_count].timestamp, sizeof(log_entries[log_count].timestamp), "2023-10-01 10:00");
        strncpy(log_entries[log_count].username, username, sizeof(log_entries[log_count].username));
        strncpy(log_entries[log_count].action, action, sizeof(log_entries[log_count].action));
        log_count++;
    }
}

void store_log_to_file(const char *filepath) {
    FILE *file = fopen(filepath, "w");
    if (file == NULL) {
        perror("Failed to open file for logging");
        return;
    }
    for (int i = 0; i < log_count; i++) {
        fprintf(file, "%s | %s | %s\n", log_entries[i].timestamp, log_entries[i].username, log_entries[i].action);
    }
    fclose(file);
}

int detect_intrusion(const char *filename) {
    struct stat file_stat;
    if (stat(filename, &file_stat) == -1) {
        perror("Could not stat file");
        return -1;
    }
    // Basic check: If there are more than THRESHOLD_LOGIN_ATTEMPTS
    if (file_stat.st_size > THRESHOLD_LOGIN_ATTEMPTS * sizeof(LogEntry)) {
        return 1; // Intrusion detected!
    }
    return 0; // No intrusion
}

void scan_directory(const char *directory_path) {
    struct dirent *entry;
    DIR *dir = opendir(directory_path);
    if (dir == NULL) {
        perror("Failed to open directory");
        return;
    }
    
    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_type == DT_REG) {
            char file_path[MAX_FILENAME_LENGTH];
            snprintf(file_path, sizeof(file_path), "%s/%s", directory_path, entry->d_name);
            if (detect_intrusion(file_path)) {
                printf("Intrusion detected in file: %s\n", file_path);
            }
        }
    }

    closedir(dir);
}

void simulate_login_attempts(const char *username) {
    for (int i = 0; i < THRESHOLD_LOGIN_ATTEMPTS + 2; i++) {
        log_event(username, "LOGIN ATTEMPT");
        if (i >= THRESHOLD_LOGIN_ATTEMPTS) {
            printf("Warning: Too many login attempts by user %s!\n", username);
        }
    }
}

int main(void) {
    const char *log_file_path = "/tmp/intrusion_log.txt";
    const char *scan_directory_path = "/tmp/";
    
    printf("Starting the Intrusion Detection System...\n");

    // Simulate login attempts for a user
    const char *username = "testuser";
    simulate_login_attempts(username);

    // Store the logs to file
    store_log_to_file(log_file_path);
    printf("Log events stored in %s\n", log_file_path);

    // Scan the specified directory for intrusion
    scan_directory(scan_directory_path);

    return 0;
}