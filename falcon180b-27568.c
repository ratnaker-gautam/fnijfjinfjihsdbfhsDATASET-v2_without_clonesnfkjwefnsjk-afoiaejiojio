//Falcon-180B DATASET v1.0 Category: System event logger ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000

typedef struct {
    time_t timestamp;
    char message[100];
} LogEntry;

LogEntry log[MAX_LOG_ENTRIES];
int log_index = 0;

void write_to_log(char* message) {
    time_t now = time(NULL);
    strftime(log[log_index].message, 100, "%Y-%m-%d %H:%M:%S", localtime(&now));
    strcat(log[log_index].message, message);
    log_index++;
    if (log_index >= MAX_LOG_ENTRIES) {
        log_index = 0;
    }
}

void print_log() {
    int i;
    for (i = 0; i < MAX_LOG_ENTRIES; i++) {
        printf("%s\n", log[i].message);
    }
}

int main() {
    int choice;
    char message[100];

    do {
        printf("Enter your message: ");
        scanf("%s", message);
        write_to_log(message);
        printf("Message logged successfully.\n");
        printf("1. Print log\n2. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                print_log();
                break;
            case 2:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 2);

    return 0;
}