//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_EVENTS 100
#define EVENT_LOG_FILE "event_log.txt"

typedef struct {
    time_t timestamp;
    char event_type[50];
    char details[200];
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int count;
} EventLog;

void initializeEventLog(EventLog *log) {
    log->count = 0;
}

void logEvent(EventLog *log, const char *event_type, const char *details) {
    if (log->count >= MAX_EVENTS) {
        fprintf(stderr, "Event log is full!\n");
        return;
    }
    Event *event = &log->events[log->count++];
    event->timestamp = time(NULL);
    strncpy(event->event_type, event_type, sizeof(event->event_type) - 1);
    strncpy(event->details, details, sizeof(event->details) - 1);
}

void writeLogToFile(const EventLog *log, const char *filename) {
    FILE *file = fopen(filename, "a");
    if (!file) {
        perror("Could not open log file");
        return;
    }
    for (int i = 0; i < log->count; i++) {
        fprintf(file, "[%ld] %s: %s\n", log->events[i].timestamp, log->events[i].event_type, log->events[i].details);
    }
    fclose(file);
}

void detectIntrusion(const char *activity, EventLog *log) {
    if (strstr(activity, "failed login") != NULL) {
        logEvent(log, "Intrusion Attempt", activity);
    } else if (strstr(activity, "unauthorized access") != NULL) {
        logEvent(log, "Unauthorized Access", activity);
    } else if (strstr(activity, "malware detected") != NULL) {
        logEvent(log, "Malware Alert", activity);
    }
}

void simulateActivity(EventLog *log) {
    char *activities[] = {
        "User1 logged in",
        "User1 failed login attempt",
        "User2 logged out",
        "User3 unauthorized access to /root",
        "Malware detected in system files",
        "System scan completed without issues",
    };

    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        int index = rand() % (sizeof(activities) / sizeof(activities[0]));
        detectIntrusion(activities[index], log);
        sleep(1);  // Simulate time delay for activities
    }
}

void printEventLog(const EventLog *log) {
    for (int i = 0; i < log->count; i++) {
        printf("[%ld] %s: %s\n", log->events[i].timestamp, log->events[i].event_type, log->events[i].details);
    }
}

void cleanupLog(EventLog *log) {
    memset(log, 0, sizeof(EventLog));
}

int main() {
    EventLog log;
    initializeEventLog(&log);
    
    simulateActivity(&log);
    writeLogToFile(&log, EVENT_LOG_FILE);
    printEventLog(&log);
    cleanupLog(&log);
    
    return 0;
}