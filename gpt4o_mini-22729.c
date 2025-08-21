//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define LOG_FILE "system_log.txt"

// Structure for a log entry
typedef struct {
    time_t timestamp;
    char action[256];
    char source_ip[16];
    char dest_ip[16];
} LogEntry;

// Structure for the Intrusion Detection System
typedef struct {
    LogEntry entries[MAX_LOG_ENTRIES];
    int count;
} IDS;

// Function for initializing the IDS
void init_ids(IDS *ids) {
    ids->count = 0;
}

// Function for adding a log entry
void add_log_entry(IDS *ids, const char *action, const char *source_ip, const char *dest_ip) {
    if (ids->count < MAX_LOG_ENTRIES) {
        LogEntry *entry = &ids->entries[ids->count++];
        entry->timestamp = time(NULL);
        strncpy(entry->action, action, sizeof(entry->action));
        strncpy(entry->source_ip, source_ip, sizeof(entry->source_ip));
        strncpy(entry->dest_ip, dest_ip, sizeof(entry->dest_ip));
    } else {
        printf("Log entries limit reached. Cannot log new entry.\n");
    }
}

// Function for detecting suspicious log entries
void detect_intrusions(IDS *ids) {
    printf("Detecting intrusions...\n");
    for (int i = 0; i < ids->count; i++) {
        LogEntry *entry = &ids->entries[i];
        if (strstr(entry->action, "failed login") != NULL) {
            printf("Suspicious activity detected!\n");
            printf("Timestamp: %s", ctime(&entry->timestamp));
            printf("Action: %s\n", entry->action);
            printf("Source IP: %s\n", entry->source_ip);
            printf("Destination IP: %s\n\n", entry->dest_ip);
        }
    }
}

// Function to save logs to a file
void save_logs_to_file(IDS *ids) {
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        fprintf(stderr, "Error: Could not open log file.\n");
        return;
    }
    for (int i = 0; i < ids->count; i++) {
        LogEntry *entry = &ids->entries[i];
        fprintf(file, "%s | %s | %s | %s\n", ctime(&entry->timestamp), entry->action, entry->source_ip, entry->dest_ip);
    }
    fclose(file);
}

// Function to read logs from a file (for testing)
void read_logs_from_file(IDS *ids) {
    FILE *file = fopen(LOG_FILE, "r");
    if (!file) {
        fprintf(stderr, "Error: Could not open log file.\n");
        return;
    }
    while (!feof(file)) {
        char line[512];
        if (fgets(line, sizeof(line), file)) {
            char *token = strtok(line, " | ");
            time_t timestamp = time(NULL);
            strncpy(ids->entries[ids->count].action, token, sizeof(ids->entries[ids->count].action));
            ids->entries[ids->count].timestamp = timestamp; // Just to simulate
            token = strtok(NULL, " | ");
            strncpy(ids->entries[ids->count].source_ip, token, sizeof(ids->entries[ids->count].source_ip));
            token = strtok(NULL, " | ");
            strncpy(ids->entries[ids->count].dest_ip, token, sizeof(ids->entries[ids->count].dest_ip));
            ids->count++;
        }
    }
    fclose(file);
}

int main() {
    IDS ids;
    init_ids(&ids);

    // Simulating log entries
    add_log_entry(&ids, "successful login", "192.168.1.10", "192.168.1.1");
    add_log_entry(&ids, "failed login attempt", "192.168.1.12", "192.168.1.1");
    add_log_entry(&ids, "file access", "192.168.1.15", "192.168.1.1");
    add_log_entry(&ids, "failed login attempt", "192.168.1.12", "192.168.1.1");
    add_log_entry(&ids, "successful logout", "192.168.1.10", "192.168.1.1");

    // Store logs into file
    save_logs_to_file(&ids);

    // Detect possible intrusions based on logs
    detect_intrusions(&ids);

    return 0;
}