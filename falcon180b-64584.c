//Falcon-180B DATASET v1.0 Category: System event logger ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100

typedef struct log_entry {
    time_t timestamp;
    char message[80];
} log_entry_t;

log_entry_t log[MAX_LOG_ENTRIES];
int num_entries = 0;

void log_event(char* message) {
    time_t now = time(NULL);
    if (num_entries >= MAX_LOG_ENTRIES) {
        printf("Error: Log is full! \n");
        return;
    }
    strncpy(log[num_entries].message, message, 79);
    log[num_entries].timestamp = now;
    num_entries++;
    printf("Event logged: %s\n", message);
}

void display_log() {
    printf("Log:\n");
    printf("-------------------------------\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", ctime(&log[i].timestamp), log[i].message);
    }
}

int main() {
    srand(time(NULL));
    int choice;
    do {
        printf("1. Log an event\n");
        printf("2. Display log\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                printf("Enter your message: ");
                char message[80];
                scanf("%s", message);
                log_event(message);
                break;
            case 2:
                display_log();
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! \n");
        }
    } while(choice!= 3);
    return 0;
}