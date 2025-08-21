//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_EVENTS 1000
#define MAX_EVENT_LEN 256
#define EVENT_TYPE_LEN 16
#define SEPARATOR "----------------------------------------"
typedef struct {
    char timestamp[20];
    char event_type[EVENT_TYPE_LEN];
    char event_description[MAX_EVENT_LEN];
} EventLog;
EventLog event_log[MAX_EVENTS];
int event_count = 0;
void log_event(char *event_type, char *event_description) {
    if (event_count >= MAX_EVENTS) {
        printf("Event log is full.\n");
        return;
    }
    time_t now;
    struct tm *local;
    char timestamp[20];
    now = time(NULL);
    local = localtime(&now);
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", local);
    strcpy(event_log[event_count].timestamp, timestamp);
    strcpy(event_log[event_count].event_type, event_type);
    strcpy(event_log[event_count].event_description, event_description);
    event_count++;
}
int main() {
    int i;
    char event_type[EVENT_TYPE_LEN];
    char event_description[MAX_EVENT_LEN];
    while (1) {
        printf("%s\n", SEPARATOR);
        printf("Enter event type (or 'quit' to exit): ");
        fgets(event_type, EVENT_TYPE_LEN, stdin);
        event_type[strcspn(event_type, "\n")] = 0;
        if (strcmp(event_type, "quit") == 0) {
            break;
        }
        printf("Enter event description: ");
        fgets(event_description, MAX_EVENT_LEN, stdin);
        event_description[strcspn(event_description, "\n")] = 0;
        log_event(event_type, event_description);
    }
    printf("%s\n", SEPARATOR);
    printf("Event log:\n");
    for (i = 0; i < event_count; i++) {
        printf("%s\n", event_log[i].timestamp);
        printf("%s: %s\n", event_log[i].event_type, event_log[i].event_description);
    }
    return 0;
}