//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000
#define EVENT_FILE "events.log"

typedef struct {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int num_events = 0;

void log_event(char* message) {
    if (num_events >= MAX_EVENTS) {
        printf("Event buffer is full.\n");
        return;
    }

    strncpy(events[num_events].message, message, MAX_EVENT_SIZE);
    events[num_events].timestamp = time(NULL);
    num_events++;
}

void save_events() {
    FILE* file = fopen(EVENT_FILE, "w");
    if (file == NULL) {
        printf("Failed to open event file.\n");
        return;
    }

    for (int i = 0; i < num_events; i++) {
        fprintf(file, "%s %ld\n", events[i].message, events[i].timestamp);
    }

    fclose(file);
}

void load_events() {
    FILE* file = fopen(EVENT_FILE, "r");
    if (file == NULL) {
        printf("Event file not found.\n");
        return;
    }

    char line[MAX_EVENT_SIZE];
    while (fgets(line, MAX_EVENT_SIZE, file)!= NULL) {
        log_event(line);
    }

    fclose(file);
}

void print_events() {
    for (int i = 0; i < num_events; i++) {
        printf("%s %ld\n", events[i].message, events[i].timestamp);
    }
}

int main() {
    srand(time(NULL));

    log_event("System initialized.");
    log_event("Cyberpunk event logger online.");

    int choice;
    do {
        printf("\nCyberpunk Event Logger\n");
        printf("1. Log event\n");
        printf("2. Save events\n");
        printf("3. Load events\n");
        printf("4. Print events\n");
        printf("5. Exit\n");
        printf("> ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char message[MAX_EVENT_SIZE];
                printf("Enter event message: ");
                fgets(message, MAX_EVENT_SIZE, stdin);
                log_event(message);
                break;
            case 2:
                save_events();
                break;
            case 3:
                load_events();
                break;
            case 4:
                print_events();
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 5);

    return 0;
}