//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_LINE_SIZE 1024
#define MAX_FILE_SIZE (1024 * 1024) // 1MB
#define MAX_EVENTS 100

typedef struct {
    char filename[MAX_LINE_SIZE];
    int event_count;
} Event;

void log_event(const char* filename) {
    printf("Event: %s\n", filename);
}

int main() {
    int num_events = 0;
    Event events[MAX_EVENTS];
    char line[MAX_LINE_SIZE];
    FILE* fp;
    char* token;
    int i;

    // Initialize event array
    for (i = 0; i < MAX_EVENTS; i++) {
        strcpy(events[i].filename, "");
        events[i].event_count = 0;
    }

    // Open log file for reading
    fp = fopen("/var/log/syslog", "r");
    if (fp == NULL) {
        printf("Error opening log file: %s\n", strerror(errno));
        exit(1);
    }

    // Read log file line by line
    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        // Parse line for relevant events
        token = strtok(line, " ");
        while (token!= NULL) {
            if (strstr(token, "authentication failure")!= NULL) {
                num_events++;
                if (num_events > MAX_EVENTS) {
                    printf("Too many events, stopping...\n");
                    exit(1);
                }
                strcpy(events[num_events - 1].filename, line);
                events[num_events - 1].event_count++;
            }
            token = strtok(NULL, " ");
        }
    }

    // Close log file
    fclose(fp);

    // Print event summary
    printf("Summary:\n");
    for (i = 0; i < num_events; i++) {
        printf("Filename: %s\n", events[i].filename);
        printf("Event count: %d\n", events[i].event_count);
        printf("\n");
    }

    return 0;
}