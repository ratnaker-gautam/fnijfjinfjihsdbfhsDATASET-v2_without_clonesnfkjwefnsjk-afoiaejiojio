//Falcon-180B DATASET v1.0 Category: System event logger ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_LENGTH 100
#define MAX_EVENT_NUMBER 1000

struct event {
    time_t timestamp;
    char message[MAX_EVENT_LENGTH];
};

int event_number = 0;

FILE *logfile;

void open_logfile(void) {
    logfile = fopen("event_log.txt", "a");
    if (logfile == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }
}

void close_logfile(void) {
    fclose(logfile);
}

void log_event(const char *message) {
    if (event_number >= MAX_EVENT_NUMBER) {
        printf("Maximum number of events reached.\n");
        return;
    }

    struct event event;
    event.timestamp = time(NULL);
    strncpy(event.message, message, MAX_EVENT_LENGTH);

    fprintf(logfile, "Timestamp: %s\nMessage: %s\n", ctime(&event.timestamp), event.message);
    event_number++;
}

int main(void) {
    open_logfile();

    log_event("Program started.");

    int choice;
    do {
        printf("\n");
        printf("1. Log an event\n");
        printf("2. View log\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter your message: ");
            char message[MAX_EVENT_LENGTH];
            fgets(message, MAX_EVENT_LENGTH, stdin);
            log_event(message);
            break;

        case 2:
            rewind(logfile);
            while (fgets(message, MAX_EVENT_LENGTH, logfile)!= NULL) {
                printf("%s", message);
            }
            break;

        case 3:
            close_logfile();
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}