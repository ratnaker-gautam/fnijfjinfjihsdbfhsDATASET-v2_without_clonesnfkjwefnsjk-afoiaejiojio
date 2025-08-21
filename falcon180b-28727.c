//Falcon-180B DATASET v1.0 Category: System event logger ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_SIZE 1024

typedef struct event_s {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} event_t;

void log_event(const char* message) {
    event_t event;
    strncpy(event.message, message, MAX_EVENT_SIZE - 1);
    event.message[MAX_EVENT_SIZE - 1] = '\0';
    event.timestamp = time(NULL);

    FILE* log_file = fopen(LOG_FILE, "a");
    if (log_file!= NULL) {
        fprintf(log_file, "%s - %ld\n", event.message, event.timestamp);
        fclose(log_file);
    }
}

int main() {
    log_event("Program started");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Do something\n");
        printf("2. Do something else\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                log_event("Option 1 selected");
                break;
            case 2:
                log_event("Option 2 selected");
                break;
            case 3:
                log_event("Program ended");
                break;
            default:
                log_event("Invalid option selected");
        }
    } while (choice!= 3);

    return 0;
}