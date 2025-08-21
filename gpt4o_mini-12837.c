//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <time.h>

#define LOG_FILE "ids_log.txt"
#define MAX_PATH_LENGTH 512
#define MAX_FILE_NAME_LENGTH 256
#define MAX_LOG_ENTRIES 1000

typedef struct {
    char fileName[MAX_FILE_NAME_LENGTH];
    time_t timestamp;
} LogEntry;

LogEntry logs[MAX_LOG_ENTRIES];
int log_count = 0;

void log_event(const char *fileName) {
    if (log_count < MAX_LOG_ENTRIES) {
        strncpy(logs[log_count].fileName, fileName, MAX_FILE_NAME_LENGTH);
        logs[log_count].timestamp = time(NULL);
        log_count++;
    }
}

void write_log_to_file() {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Unable to open log file");
        return;
    }

    for (int i = 0; i < log_count; i++) {
        fprintf(file, "File: %s, Time: %s", logs[i].fileName, ctime(&logs[i].timestamp));
    }

    fclose(file);
    log_count = 0;
}

void monitor_directory(const char *path) {
    DIR *dir;
    struct dirent *entry;
    struct stat file_stat;

    if ((dir = opendir(path)) == NULL) {
        perror("Unable to open directory");
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        char full_path[MAX_PATH_LENGTH];
        snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name);
        if (stat(full_path, &file_stat) == -1) {
            perror("Unable to get file status");
            continue;
        }

        if (S_ISREG(file_stat.st_mode)) {
            log_event(full_path);
        }
    }
    closedir(dir);
}

void show_logs() {
    FILE *file = fopen(LOG_FILE, "r");
    if (file == NULL) {
        perror("Unable to open log file for reading");
        return;
    }

    char line[512];
    printf("=== Intrusion Detection System Log ===\n");
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);
}

int main(int argc, char *argv[]) {
    char *monitor_path = "."; // Default to current directory

    if (argc > 1) {
        monitor_path = argv[1];
    }

    printf("Monitoring directory: %s\n", monitor_path);
    while (1) {
        monitor_directory(monitor_path);
        write_log_to_file();
        sleep(10); // Wait before checking again for changes
    }

    show_logs(); // This will never be reached, but good practice to have
    return 0;
}