//Gemma-7B DATASET v1.0 Category: System event logger ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define MAX_LOG_SIZE 1024
#define MAX_LOG_ENTRIES 100

typedef struct LogEntry {
    char timestamp[26];
    char event_name[128];
    int event_data;
    struct LogEntry* next;
} LogEntry;

LogEntry* log_head = NULL;

void log_event(char* event_name, int event_data) {
    LogEntry* new_entry = malloc(sizeof(LogEntry));
    new_entry->timestamp[0] = 'A' + rand() % 26;
    new_entry->event_name[0] = '\0';
    strcpy(new_entry->event_name, event_name);
    new_entry->event_data = event_data;
    new_entry->next = NULL;

    if (log_head == NULL) {
        log_head = new_entry;
    } else {
        LogEntry* tail = log_head;
        while (tail->next) {
            tail = tail->next;
        }
        tail->next = new_entry;
    }

    if (log_size() >= MAX_LOG_ENTRIES) {
        log_flush();
    }
}

int log_size() {
    LogEntry* current = log_head;
    int size = 0;
    while (current) {
        size++;
        current = current->next;
    }
    return size;
}

void log_flush() {
    LogEntry* old_head = log_head;
    log_head = NULL;
    free(old_head);
}

int main() {
    log_event("System boot", 0);
    log_event("User login", 1234);
    log_event("File download", 500);
    log_flush();
    log_event("System shutdown", 0);

    printf("Log entries:\n");
    LogEntry* current = log_head;
    while (current) {
        printf("Timestamp: %c, Event name: %s, Event data: %d\n", current->timestamp, current->event_name, current->event_data);
        current = current->next;
    }

    return 0;
}