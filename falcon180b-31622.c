//Falcon-180B DATASET v1.0 Category: System event logger ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "c_system_event_logger.log"
#define MAX_LINE_LENGTH 1024
#define MAX_ENTRIES 1000

typedef struct {
    char timestamp[30];
    char event[MAX_LINE_LENGTH];
} log_entry;

int num_entries = 0;
log_entry log[MAX_ENTRIES];

void log_event(char* event) {
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    strftime(log[num_entries].timestamp, 30, "%Y-%m-%d %H:%M:%S", tm);
    strncpy(log[num_entries].event, event, MAX_LINE_LENGTH - 1);
    log[num_entries].event[MAX_LINE_LENGTH - 1] = '\0';
    num_entries++;
    if (num_entries >= MAX_ENTRIES) {
        num_entries = 0;
    }
}

void write_to_file() {
    FILE* fp = fopen(LOG_FILE, "w");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", LOG_FILE);
        exit(1);
    }
    for (int i = 0; i < num_entries; i++) {
        fprintf(fp, "%s - %s\n", log[i].timestamp, log[i].event);
    }
    fclose(fp);
}

int main() {
    log_event("Program started");
    printf("Welcome to the C System Event Logger\n");
    log_event("User input accepted");
    char input[MAX_LINE_LENGTH];
    printf("Please enter some input: ");
    fgets(input, MAX_LINE_LENGTH, stdin);
    printf("You entered: %s\n", input);
    log_event("User input accepted");
    log_event("Program ended");
    write_to_file();
    return 0;
}