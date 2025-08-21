//MISTRAL-7B DATASET v1.0 Category: Time Travel Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LINES 100
#define LINE_LENGTH 256

struct time_travel_log {
    time_t timestamp;
    char message[LINE_LENGTH];
};

struct time_travel_log log[MAX_LINES];
int current_index = 0;

void print_menu() {
    printf("\nTime Travel Simulator Menu:\n");
    printf("1. Travel back in time\n");
    printf("2. Travel to the future\n");
    printf("3. Display current log\n");
    printf("4. Add new entry to log\n");
    printf("5. Exit\n");
}

void travel_back_in_time() {
    int travel_days;

    printf("Enter number of days to travel back in time: ");
    scanf("%d", &travel_days);

    if (current_index - travel_days < 0) {
        printf("Error: Cannot travel further back than the beginning of the log.\n");
        return;
    }

    printf("Traveling back in time to: %s", ctime(&log[current_index - travel_days].timestamp));
    current_index -= travel_days;
}

void travel_to_future() {
    int travel_days;

    printf("Enter number of days to travel to the future: ");
    scanf("%d", &travel_days);

    current_index += travel_days;

    if (current_index >= MAX_LINES) {
        printf("Error: Cannot travel further into the future than the end of the log.\n");
        return;
    }

    printf("Traveling to the future to: %s", ctime(&log[current_index].timestamp));
}

void display_log() {
    printf("\nCurrent log:\n");

    for (int i = current_index; i >= 0 && i < MAX_LINES; i--) {
        printf("%s", ctime(&log[i].timestamp));
        printf("%s\n", log[i].message);
    }
}

void add_new_entry() {
    time_t current_time;
    char input[LINE_LENGTH];

    current_time = time(NULL);

    printf("Enter message to add to the log: ");
    fgets(input, LINE_LENGTH, stdin);

    strtok(input, "\n"); // remove newline character

    strcpy(log[current_index].message, input);
    log[current_index].timestamp = current_time;

    printf("Added new entry to the log at: %s", ctime(&current_time));
    current_index++;
}

int main() {
    int choice;

    while (1) {
        print_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                travel_back_in_time();
                break;
            case 2:
                travel_to_future();
                break;
            case 3:
                display_log();
                break;
            case 4:
                add_new_entry();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}