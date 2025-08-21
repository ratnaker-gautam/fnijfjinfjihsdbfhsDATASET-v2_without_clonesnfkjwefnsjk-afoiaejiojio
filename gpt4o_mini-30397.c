//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: Cryptic
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define LOGFILE "event.log"
#define MAX_EVENTS 100

typedef struct {
    char timestamp[30];
    char event[256];
} Event;

Event log_events[MAX_EVENTS];
int event_count = 0;

void log_event(const char *event_msg) {
    if (event_count >= MAX_EVENTS) {
        fprintf(stderr, "Log capacity reached. Unable to log new events.\n");
        return;
    }
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(log_events[event_count].timestamp, sizeof(log_events[event_count].timestamp), "%Y-%m-%d %H:%M:%S", tm_info);
    strncpy(log_events[event_count].event, event_msg, sizeof(log_events[event_count].event) - 1);
    log_events[event_count].event[sizeof(log_events[event_count].event) - 1] = '\0'; // Ensure null termination
    event_count++;
}

void save_log_to_file() {
    FILE *file = fopen(LOGFILE, "a");
    if (!file) {
        perror("Unable to open log file for writing");
        return;
    }
    for (int i = 0; i < event_count; i++) {
        fprintf(file, "[%s] %s\n", log_events[i].timestamp, log_events[i].event);
    }
    fclose(file);
    event_count = 0; // Reset event count after saving
}

void clear_log() {
    FILE *file = fopen(LOGFILE, "w");
    if (!file) {
        perror("Unable to clear log file");
        return;
    }
    fclose(file);
}

void print_log() {
    FILE *file = fopen(LOGFILE, "r");
    if (!file) {
        perror("Unable to open log file for reading");
        return;
    }
    char buffer[512];
    while (fgets(buffer, sizeof(buffer), file)) {
        fputs(buffer, stdout);
    }
    fclose(file);
}

int main() {
    char command[256];
    
    printf("Cryptic Event Logger: Your log awaits!\n");
    
    while (1) {
        printf("\nEnter event (or type 'exit' to quit, 'print' to view log, 'clear' to clear log): ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            clearerr(stdin);
            continue;
        }
        
        command[strcspn(command, "\n")] = 0; // Remove newline
        
        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "print") == 0) {
            print_log();
        } else if (strcmp(command, "clear") == 0) {
            clear_log();
            printf("Log cleared!\n");
        } else {
            log_event(command);
            printf("Event logged: %s\n", command);
            save_log_to_file();
        }
    }
    
    printf("Exiting cryptic realm of logging. Farewell!\n");
    return 0;
}