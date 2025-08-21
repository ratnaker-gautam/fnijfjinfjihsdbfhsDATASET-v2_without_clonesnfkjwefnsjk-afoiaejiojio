//Falcon-180B DATASET v1.0 Category: System event logger ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define MAX_EVENT_SIZE 100

typedef struct {
    char event[MAX_EVENT_SIZE];
    char description[MAX_EVENT_SIZE];
} Event;

typedef struct {
    Event log[MAX_LOG_SIZE];
    int size;
} Logger;

void init_logger(Logger* logger) {
    logger->size = 0;
}

void log_event(Logger* logger, const char* event, const char* description) {
    if (logger->size >= MAX_LOG_SIZE) {
        printf("Error: Logger is full.\n");
        return;
    }

    strcpy(logger->log[logger->size].event, event);
    strcpy(logger->log[logger->size].description, description);

    logger->size++;
}

void print_log(Logger* logger) {
    printf("=== Logger ===\n");

    for (int i = 0; i < logger->size; i++) {
        printf("%d. Event: %s, Description: %s\n", i + 1, logger->log[i].event, logger->log[i].description);
    }
}

int main() {
    Logger logger;
    init_logger(&logger);

    log_event(&logger, "Program started", "Peaceful programming begins");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log event\n");
        printf("2. Print log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                char event[MAX_EVENT_SIZE];
                char description[MAX_EVENT_SIZE];

                printf("Enter event: ");
                scanf("%s", event);

                printf("Enter description: ");
                scanf("%s", description);

                log_event(&logger, event, description);
                break;
            }

            case 2: {
                print_log(&logger);
                break;
            }

            case 3: {
                printf("Exiting...\n");
                break;
            }

            default: {
                printf("Invalid choice.\n");
            }
        }
    } while (choice!= 3);

    return 0;
}