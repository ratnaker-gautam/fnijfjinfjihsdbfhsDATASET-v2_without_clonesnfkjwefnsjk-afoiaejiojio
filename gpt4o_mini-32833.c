//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LOG_ENTRIES 100
#define MAX_ENTRY_LENGTH 256

typedef struct {
    char timestamp[20];
    char event_description[MAX_ENTRY_LENGTH];
} LogEntry;

typedef struct {
    LogEntry entries[MAX_LOG_ENTRIES];
    int count;
} LogSystem;

void log_event(LogSystem *log_sys, const char *description) {
    if(log_sys->count < MAX_LOG_ENTRIES) {
        time_t now = time(NULL);
        strftime(log_sys->entries[log_sys->count].timestamp, sizeof(log_sys->entries[log_sys->count].timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
        strncpy(log_sys->entries[log_sys->count].event_description, description, MAX_ENTRY_LENGTH);
        log_sys->count++;
    } else {
        printf("Log is full, cannot log new events.\n");
    }
}

void display_logs(LogSystem *log_sys) {
    printf("\n--- Log Entries ---\n");
    for(int i = 0; i < log_sys->count; i++) {
        printf("[%s] %s\n", log_sys->entries[i].timestamp, log_sys->entries[i].event_description);
    }
}

void simulate_intrusion_detection(LogSystem *log_sys) {
    printf("\nVerily, we shall watch and wait for intrusions...\n");
    
    // Simulate some events
    log_event(log_sys, "A shadow lurks near the gates.");
    sleep(1);
    log_event(log_sys, "Whispers of the night echo in the chamber.");
    sleep(1);
    log_event(log_sys, "The alarm bells ring in haste!");
    sleep(1);
    log_event(log_sys, "Alas! An unfamiliar specter wanders within!");
}

int main() {
    LogSystem log_sys = { .count = 0 };
    
    printf("Enter the realm of intrusion detection!\n");
    
    simulate_intrusion_detection(&log_sys);
    display_logs(&log_sys);

    return 0;
}