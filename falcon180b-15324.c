//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define MAX_LOG_ENTRIES 1000

// Log entry structure
typedef struct {
    char ip_address[16];
    char date[20];
    char time[9];
    char request[100];
} log_entry;

// Function to add log entry
void add_log_entry(log_entry *log, int index, char *ip_address, char *request) {
    strcpy(log[index].ip_address, ip_address);
    strcpy(log[index].request, request);
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(log[index].date, 20, "%Y-%m-%d", t);
    strftime(log[index].time, 9, "%H:%M:%S", t);
}

// Function to print log entries
void print_log_entries(log_entry *log, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s - %s - %s - %s\n", log[i].ip_address, log[i].date, log[i].time, log[i].request);
    }
}

// Function to detect intrusion
int detect_intrusion(log_entry *log, int count) {
    int intrusion_detected = 0;
    for (int i = 0; i < count - 1; i++) {
        if (strcmp(log[i].ip_address, log[i+1].ip_address) == 0) {
            if (strcmp(log[i].request, log[i+1].request)!= 0) {
                intrusion_detected = 1;
                break;
            }
        }
    }
    return intrusion_detected;
}

// Main function
int main() {
    log_entry log[MAX_LOG_SIZE];
    int log_count = 0;
    char input[100];

    // Initialize log
    for (int i = 0; i < MAX_LOG_SIZE; i++) {
        strcpy(log[i].ip_address, "");
        strcpy(log[i].request, "");
    }

    // Main loop
    while (1) {
        printf("Enter request (or 'quit' to exit): ");
        scanf("%s", input);
        if (strcmp(input, "quit") == 0) {
            break;
        }

        // Add log entry
        add_log_entry(log, log_count, input, input);
        log_count++;

        // Check for intrusion
        if (detect_intrusion(log, log_count)) {
            printf("Intrusion detected!\n");
        }

        // Print log entries
        if (log_count >= MAX_LOG_ENTRIES) {
            printf("Log full, oldest entries will be overwritten.\n");
            log_count = MAX_LOG_ENTRIES;
        }
        print_log_entries(log, log_count);
    }

    return 0;
}