//Falcon-180B DATASET v1.0 Category: System event logger ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENT_NUM 1000

typedef struct {
    char event_name[MAX_EVENT_SIZE];
    char event_type[MAX_EVENT_SIZE];
    char event_data[MAX_EVENT_SIZE];
    time_t event_time;
} Event_t;

int event_count = 0;
Event_t event_log[MAX_EVENT_NUM];

void log_event(char* event_name, char* event_type, char* event_data) {
    strncpy(event_log[event_count].event_name, event_name, MAX_EVENT_SIZE);
    strncpy(event_log[event_count].event_type, event_type, MAX_EVENT_SIZE);
    strncpy(event_log[event_count].event_data, event_data, MAX_EVENT_SIZE);
    event_log[event_count].event_time = time(NULL);
    event_count++;
}

void print_event_log() {
    printf("Event Log:\n");
    printf("--------------------\n");
    for (int i = 0; i < event_count; i++) {
        printf("Event %d:\n", i+1);
        printf("Name: %s\n", event_log[i].event_name);
        printf("Type: %s\n", event_log[i].event_type);
        printf("Data: %s\n", event_log[i].event_data);
        printf("Time: %s\n", ctime(&event_log[i].event_time));
        printf("--------------------\n");
    }
}

int main() {
    log_event("Program Start", "INFO", "Program started successfully!");
    log_event("Variable Initialization", "INFO", "Initialized all variables.");
    log_event("Recursive Function Call", "INFO", "Called recursive function.");
    log_event("Recursive Function Return", "INFO", "Returned from recursive function.");
    log_event("Program End", "INFO", "Program ended successfully!");

    print_event_log();

    return 0;
}