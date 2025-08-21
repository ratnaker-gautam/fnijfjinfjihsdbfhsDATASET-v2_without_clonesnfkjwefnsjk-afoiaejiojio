//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_LOG_FILE "event_log.txt"

typedef struct {
    char description[50];
    time_t timestamp;
} Event;

FILE *eventLog;
int eventCount = 0;

void initEventLog() {
    eventLog = fopen(EVENT_LOG_FILE, "w");
    if (eventLog == NULL) {
        printf("Error: Could not open event log file.\n");
        exit(1);
    }
    fprintf(eventLog, "Event Log for Romeo and Juliet\n");
}

void logEvent(char *description) {
    if (eventCount >= MAX_EVENTS) {
        printf("Error: Event log is full.\n");
        return;
    }
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char timestampStr[20];
    strftime(timestampStr, 20, "%Y-%m-%d %H:%M:%S", tm);
    sprintf(description, "%s - %s", description, timestampStr);
    fprintf(eventLog, "%s\n", description);
    eventCount++;
}

void printEventLog() {
    rewind(eventLog);
    printf("Event Log:\n");
    while (fgets(eventLog, MAX_EVENTS, eventLog)!= NULL) {
        printf("%s", eventLog);
    }
}

int main() {
    initEventLog();

    logEvent("Romeo and Juliet meet at the party.");
    logEvent("Romeo and Juliet confess their love for each other.");
    logEvent("Tybalt kills Mercutio, causing Romeo to seek revenge.");
    logEvent("Romeo and Juliet get married in secret.");
    logEvent("Friar Laurence gives Juliet a potion to fake her death.");
    logEvent("Romeo thinks Juliet is dead and takes his own life.");
    logEvent("Juliet wakes up to find Romeo dead and takes her own life.");

    printEventLog();

    fclose(eventLog);
    return 0;
}