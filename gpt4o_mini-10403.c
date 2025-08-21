//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LOG_SIZE 1024
#define MAX_EVENTS 100
#define LOG_FILE "intrusion_log.txt"

typedef struct {
    char event_name[50];
    char timestamp[30];
    char details[150];
} Event;

Event events[MAX_EVENTS];
int event_count = 0;

void log_event(const char* event_name, const char* details) {
    if (event_count < MAX_EVENTS) {
        time_t now = time(NULL);
        strftime(events[event_count].timestamp, sizeof(events[event_count].timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
        strncpy(events[event_count].event_name, event_name, sizeof(events[event_count].event_name));
        strncpy(events[event_count].details, details, sizeof(events[event_count].details));
        event_count++;
    } else {
        printf("Event log is full!\n");
    }
}

void write_log_to_file() {
    int fd = open(LOG_FILE, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd < 0) {
        perror("Failed to open log file");
        return;
    }

    for (int i = 0; i < event_count; i++) {
        dprintf(fd, "[%s] %s: %s\n", events[i].timestamp, events[i].event_name, events[i].details);
    }

    close(fd);
    printf("Logs written to %s\n", LOG_FILE);
}

void detect_intrusion() {
    // Simulating sensitivity checks for unusual events
    log_event("Intrusion Detection", "Network packet flood detected.");
    log_event("Intrusion Detection", "Multiple unauthorized login attempts.");
    log_event("Intrusion Detection", "Suspicious file access: /etc/passwd");
}

void signal_handler(int signum) {
    if (signum == SIGINT) {
        printf("\nExiting intrusion detection system...\n");
        write_log_to_file();
        exit(0);
    }
}

void display_help() {
    printf("Futuristic Intrusion Detection System\n");
    printf("Commands:\n");
    printf("  start       - Start monitoring for intrusions\n");
    printf("  log         - Show current logged events\n");
    printf("  help        - Show this help message\n");
    printf("  exit        - Exit the program and save logs\n");
}

int main() {
    char command[20];

    signal(SIGINT, signal_handler);
    printf("Welcome to the Futuristic Intrusion Detection System!\n");
    display_help();

    while (1) {
        printf("\nEnter command: ");
        scanf("%19s", command);

        if (strcmp(command, "start") == 0) {
            // Simulate detection loop
            printf("Monitoring for intrusions...\n");
            for (int i = 0; i < 5; i++) {
                sleep(1); // Simulated delay for detection
                detect_intrusion();
            }
        } else if (strcmp(command, "log") == 0) {
            printf("Current logged events:\n");
            for (int i = 0; i < event_count; i++) {
                printf("[%s] %s: %s\n", events[i].timestamp, events[i].event_name, events[i].details);
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the system...\n");
            write_log_to_file();
            break;
        } else if (strcmp(command, "help") == 0) {
            display_help();
        } else {
            printf("Unknown command: %s\n", command);
        }
    }
    
    return 0;
}