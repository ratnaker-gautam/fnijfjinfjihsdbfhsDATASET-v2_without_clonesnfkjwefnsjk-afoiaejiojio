//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>

#define MAX_LOG_ENTRIES 100
#define MAX_STRING_LEN 256

typedef struct {
    char timestamp[20];
    char process_name[MAX_STRING_LEN];
    char action[MAX_STRING_LEN];
    char details[MAX_STRING_LEN];
} LogEntry;

LogEntry logs[MAX_LOG_ENTRIES];
int log_count = 0;

void log_event(const char *process_name, const char *action, const char *details) {
    if (log_count < MAX_LOG_ENTRIES) {
        time_t now = time(NULL);
        strftime(logs[log_count].timestamp, sizeof(logs[log_count].timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
        strncpy(logs[log_count].process_name, process_name, MAX_STRING_LEN);
        strncpy(logs[log_count].action, action, MAX_STRING_LEN);
        strncpy(logs[log_count].details, details, MAX_STRING_LEN);
        log_count++;
    } else {
        printf("Log is full!\n");
    }
}

void display_logs() {
    printf("Timestamp\t\tProcess Name\tAction\tDetails\n");
    printf("--------------------------------------------------------\n");
    for (int i = 0; i < log_count; i++) {
        printf("%s\t%s\t%s\t%s\n", logs[i].timestamp, logs[i].process_name, logs[i].action, logs[i].details);
    }
}

void monitor_file(const char *file_path) {
    struct stat file_stat;
    long last_size = 0;

    while (1) {
        if (stat(file_path, &file_stat) == 0) {
            if (file_stat.st_size != last_size) {
                log_event("File Monitor", "Modified", file_path);
                last_size = file_stat.st_size;
            }
        } else {
            log_event("File Monitor", "Error", "Unable to access file");
        }
        sleep(5);
    }
}

void identify_processes() {
    FILE *fp;
    char process_name[MAX_STRING_LEN];
    int count = 0;

    fp = popen("ps -eo comm", "r");
    if (fp == NULL) {
        log_event("Process Monitor", "Error", "Failed to execute ps command");
        return;
    }

    while (fgets(process_name, sizeof(process_name), fp) != NULL) {
        process_name[strcspn(process_name, "\n")] = 0;  // Remove newline character
        log_event("Process Monitor", "Running", process_name);
        count++;
    }
    pclose(fp);
}

void alert_intrusion() {
    printf("Intrusion detected! Initiating alert...\n");
    display_logs();
}

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        printf("Failed to create a child process\n");
        return 1;
    } else if (pid == 0) {
        monitor_file("/var/log/syslog");  // Monitor system log for changes
    } else {
        identify_processes();
        sleep(3);
        alert_intrusion();
    }

    return 0;
}