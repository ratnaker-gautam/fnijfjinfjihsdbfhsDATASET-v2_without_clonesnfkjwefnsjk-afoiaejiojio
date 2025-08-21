//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>

#define LOG_FILE "intrusion_log.txt"
#define MAX_LOG_ENTRIES 100
#define MAX_FILENAME_LENGTH 255

typedef struct {
    char timestamp[20];
    char event[100];
} LogEntry;

LogEntry log_entries[MAX_LOG_ENTRIES];
int log_count = 0;

void log_event(const char *event) {
    if (log_count >= MAX_LOG_ENTRIES) {
        fprintf(stderr, "Log is full, event not logged: %s\n", event);
        return;
    }

    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(log_entries[log_count].timestamp, sizeof(log_entries[log_count].timestamp), "%Y-%m-%d %H:%M:%S", tm_info);
    strncpy(log_entries[log_count].event, event, sizeof(log_entries[log_count].event));
    log_count++;
}

void save_logs() {
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        perror("Failed to open log file");
        return;
    }
    for (int i = 0; i < log_count; i++) {
        fprintf(file, "%s - %s\n", log_entries[i].timestamp, log_entries[i].event);
    }
    fclose(file);
}

void detect_intrusion(const char *filename) {
    struct stat file_stat;
    if (stat(filename, &file_stat) == -1) {
        perror("Failed to get file status");
        return;
    }

    // Simple check: if file size changes significantly
    static off_t last_size = 0;
    if (last_size != 0 && last_size != file_stat.st_size) {
        char event[150];
        snprintf(event, sizeof(event), "Intrusion detected on file '%s': size changed from %lld to %lld", filename, last_size, file_stat.st_size);
        log_event(event);
    }
    last_size = file_stat.st_size;
}

void monitor_file(const char *filename) {
    while (1) {
        detect_intrusion(filename);
        sleep(5);  // Check every 5 seconds
    }
}

void print_usage(const char *program_name) {
    printf("Usage: %s <filename_to_monitor>\n", program_name);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];

    printf("Monitoring file: %s\n", filename);
    
    // Infinite loop to monitor the file for intrusion
    monitor_file(filename);
    save_logs();  // Save logs upon exit (never reached in this example)

    return EXIT_SUCCESS;
}