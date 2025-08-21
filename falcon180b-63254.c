//Falcon-180B DATASET v1.0 Category: System event logger ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LOG_FILE "event.log"

typedef struct {
    time_t timestamp;
    char event[100];
} Event;

void log_event(char* event) {
    Event e;
    time(&e.timestamp);
    strcpy(e.event, event);
    FILE* f = fopen(LOG_FILE, "a");
    if (f == NULL) {
        printf("Error: Unable to open log file.\n");
        exit(1);
    }
    fprintf(f, "%s - %s\n", ctime(&e.timestamp), e.event);
    fclose(f);
}

int main() {
    log_event("Program started");
    int choice;
    do {
        printf("\nWhat would you like to do?\n");
        printf("1. Log an event\n");
        printf("2. View log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                char event[100];
                printf("Enter event: ");
                scanf("%s", event);
                log_event(event);
                break;
            case 2:
                printf("\nLog:\n");
                FILE* f = fopen(LOG_FILE, "r");
                if (f == NULL) {
                    printf("Log file is empty.\n");
                } else {
                    char line[200];
                    while (fgets(line, sizeof(line), f)!= NULL) {
                        printf("%s", line);
                    }
                    fclose(f);
                }
                break;
            case 3:
                printf("Exiting...\n");
                log_event("Program exited");
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);
    return 0;
}