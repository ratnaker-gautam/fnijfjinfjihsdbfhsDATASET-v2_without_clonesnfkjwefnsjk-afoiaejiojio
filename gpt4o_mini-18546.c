//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define EVENT_LENGTH 256

typedef struct Event {
    char description[EVENT_LENGTH];
    time_t timestamp;
} Event;

Event eventLog[MAX_EVENTS];
int eventCount = 0;

void writeLogToFile(const char *filename) {
    FILE *file = fopen(filename, "a");
    if (!file) {
        printf("O, cruel fate; the file doth refuse to open!\n");
        return;
    }
    for (int i = 0; i < eventCount; i++) {
        fprintf(file, "[%ld]: %s\n", eventLog[i].timestamp, eventLog[i].description);
    }
    fclose(file);
    printf("All tales of woe have been penned to the scroll!\n");
}

void logEvent(const char *description) {
    if (eventCount < MAX_EVENTS) {
        strcpy(eventLog[eventCount].description, description);
        eventLog[eventCount].timestamp = time(NULL);
        eventCount++;
        printf("A new event hath been logged: %s\n", description);
    } else {
        printf("Alas! The log doth overflow with too many events!\n");
    }
}

void displayLog() {
    for (int i = 0; i < eventCount; i++) {
        printf("[%ld]: %s\n", eventLog[i].timestamp, eventLog[i].description);
    }
}

void lament(void) {
    printf("Enter a lament to echo into destiny (type 'exit' to conclude):\n");
    char buffer[EVENT_LENGTH];
    while (1) {
        fgets(buffer, EVENT_LENGTH, stdin);
        buffer[strcspn(buffer, "\n")] = '\0'; // Remove new line character

        if (strcmp(buffer, "exit") == 0) {
            printf("The curtain falls upon this tragic scene.\n");
            break;
        }
        
        logEvent(buffer);
    }
}

void displayMenu() {
    printf("Welcome to the Chronicle of Events!\n");
    printf("1. Log a new Event\n");
    printf("2. View all Logged Events\n");
    printf("3. Save Events to File\n");
    printf("4. Exit\n");
}

int main() {
    char choice;
    const char *filename = "event_log.txt";

    while(1) {
        displayMenu();
        printf("Choose thy fate (1-4): ");
        choice = getchar();
        getchar(); // To consume the newline

        switch (choice) {
            case '1':
                lament();
                break;
            case '2':
                displayLog();
                break;
            case '3':
                writeLogToFile(filename);
                break;
            case '4':
                printf("Fair well, dear friend. Until we meet again!\n");
                exit(0);
                break;
            default:
                printf("A choice most foul! Please select again.\n");
        }
    }
    return 0;
}