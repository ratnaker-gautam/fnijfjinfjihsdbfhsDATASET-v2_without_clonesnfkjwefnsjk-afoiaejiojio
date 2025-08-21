//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Ken Thompson
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 100

typedef struct event {
    char type[20];
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

void log_event(Event *event) {
    FILE *log_file = fopen("event_log.txt", "a");
    if(log_file == NULL) {
        printf("Error opening log file\n");
        exit(1);
    }

    fprintf(log_file, "Timestamp: %s\n", ctime(&event->timestamp));
    fprintf(log_file, "Type: %s\n", event->type);
    fprintf(log_file, "Message: %s\n\n", event->message);

    fclose(log_file);
}

void handle_event(char *message) {
    Event event;
    strcpy(event.type, "Message");
    strcpy(event.message, message);
    event.timestamp = time(NULL);

    log_event(&event);
}

int main() {
    int i;
    char message[MAX_EVENT_SIZE];

    srand(time(NULL));

    for(i = 0; i < 10; i++) {
        sprintf(message, "Event %d", i);
        handle_event(message);
    }

    return 0;
}