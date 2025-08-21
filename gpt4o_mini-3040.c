//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <errno.h>

#define LOG_FILE "system_events.log"
#define MAX_EVENTS 100
#define BUFFER_SIZE 256

// Function to get current timestamp as a string
const char* get_current_time() {
    static char buffer[BUFFER_SIZE];
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_info);
    return buffer;
}

// Function to write log entry to the log file
void log_event(const char *event) {
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }
    fprintf(file, "[%s] %s\n", get_current_time(), event);
    fclose(file);
}

// Function to simulate event generation
void generate_events() {
    const char *events[MAX_EVENTS] = {
        "System booted",
        "User logged in",
        "File created: /tmp/testfile.txt",
        "File deleted: /tmp/testfile.txt",
        "User logged out",
        "System halt initiated",
        "System resuming",
        "Network interface up",
        "Network interface down",
        "USB device connected",
        "USB device disconnected",
        "Memory usage increased",
        "Disk space low on /dev/sda1",
        "User executed command: ls",
        "User executed command: rm -rf /tmp",
        "Process started: example_process",
        "Process terminated: example_process",
        "Kernel panic occurred",
        "System update completed",
        "Firewall rule added",
        "Firewall rule removed",
        "Software installed: libexample",
        "Software removed: libexample",
        "Configuration changed: /etc/sysctl.conf",
        "Scheduled job executed: backup.sh"
    };

    int event_count = sizeof(events) / sizeof(events[0]);
    for (int i = 0; i < event_count; i++) {
        log_event(events[i]);
        sleep(1); // Simulate time delay between events
    }
}

// Main function
int main(int argc, char *argv[]) {
    struct stat st;

    // Check if log file exists and create if not
    if (stat(LOG_FILE, &st) != 0) {
        FILE *file = fopen(LOG_FILE, "w");
        if (!file) {
            perror("Could not create log file");
            exit(EXIT_FAILURE);
        }
        fclose(file);
    }

    log_event("Event logging started.");
    generate_events();
    log_event("Event logging finished.");

    return 0;
}