//Falcon-180B DATASET v1.0 Category: System event logger ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_SIZE 1000
#define MAX_LOG_ENTRIES 100

typedef struct {
    char message[MAX_LOG_SIZE];
    time_t timestamp;
} LogEntry;

LogEntry log[MAX_LOG_ENTRIES];
int num_entries = 0;

void add_log_entry(char* message) {
    if (num_entries >= MAX_LOG_ENTRIES) {
        printf("Log is full! Cannot add more entries.\n");
        return;
    }
    time_t now = time(NULL);
    strftime(log[num_entries].message, MAX_LOG_SIZE, "%Y-%m-%d %H:%M:%S", localtime(&now));
    strcat(log[num_entries].message, " ");
    strcat(log[num_entries].message, message);
    num_entries++;
}

void print_log() {
    if (num_entries == 0) {
        printf("Log is empty.\n");
        return;
    }
    printf("Log:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\n", log[i].message);
    }
}

int main() {
    printf("Welcome to the Cheerful Event Logger!\n");
    add_log_entry("Program started.");

    int choice;
    while (1) {
        printf("\nWhat would you like to do?\n");
        printf("1. Add a log entry\n");
        printf("2. Print the log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char message[MAX_LOG_SIZE];
            printf("Enter your message: ");
            scanf("%s", message);
            add_log_entry(message);
            break;
        case 2:
            print_log();
            break;
        case 3:
            printf("Goodbye! Have a cheerful day!\n");
            return 0;
        default:
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}