//Falcon-180B DATASET v1.0 Category: System event logger ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENT_NUMBER 10000
#define EVENT_FILE "events.log"

typedef struct event_s {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} event_t;

FILE *event_file;
int event_number = 0;

void init_event_file() {
    event_file = fopen(EVENT_FILE, "a");
    if (event_file == NULL) {
        printf("Error opening event file.\n");
        exit(1);
    }
}

void log_event(const char *message) {
    event_t event;
    strncpy(event.message, message, MAX_EVENT_SIZE);
    event.message[MAX_EVENT_SIZE - 1] = '\0';
    event.timestamp = time(NULL);

    if (event_number >= MAX_EVENT_NUMBER) {
        printf("Maximum number of events reached.\n");
        return;
    }

    fprintf(event_file, "%s - %s\n", ctime(&event.timestamp), event.message);
    event_number++;
}

void close_event_file() {
    fclose(event_file);
}

int main() {
    init_event_file();

    log_event("Program started.");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log an event\n");
        printf("2. View event log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char message[MAX_EVENT_SIZE];
                printf("Enter event message: ");
                fgets(message, MAX_EVENT_SIZE, stdin);
                log_event(message);
                break;
            case 2:
                system("cat " EVENT_FILE);
                break;
            case 3:
                close_event_file();
                printf("Program ended.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}