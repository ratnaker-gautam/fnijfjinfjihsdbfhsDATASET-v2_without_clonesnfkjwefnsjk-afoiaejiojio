//Falcon-180B DATASET v1.0 Category: System event logger ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_ENTRIES 100
#define LOG_FILE "event_log.txt"

typedef struct {
    char date_time[20];
    char event_type[20];
    char event_desc[100];
} log_entry_t;

log_entry_t log_entries[MAX_LOG_ENTRIES];
int num_entries = 0;

void add_log_entry(char* event_type, char* event_desc) {
    if(num_entries >= MAX_LOG_ENTRIES) {
        printf("Log is full, cannot add more entries.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm* t = localtime(&now);
    strftime(log_entries[num_entries].date_time, 20, "%Y-%m-%d %H:%M:%S", t);

    strcpy(log_entries[num_entries].event_type, event_type);
    strcpy(log_entries[num_entries].event_desc, event_desc);

    num_entries++;
}

void write_to_file() {
    FILE* fp = fopen(LOG_FILE, "w");
    if(fp == NULL) {
        printf("Cannot open log file for writing.\n");
        return;
    }

    for(int i=0; i<num_entries; i++) {
        fprintf(fp, "%s - %s: %s\n", log_entries[i].date_time, log_entries[i].event_type, log_entries[i].event_desc);
    }

    fclose(fp);
}

void read_from_file() {
    FILE* fp = fopen(LOG_FILE, "r");
    if(fp == NULL) {
        printf("Cannot open log file for reading.\n");
        return;
    }

    char line[200];
    while(fgets(line, sizeof(line), fp)!= NULL) {
        printf("%s", line);
    }

    fclose(fp);
}

int main() {
    add_log_entry("Program started", "Logger initialized");

    add_log_entry("Button clicked", "User clicked the button");
    add_log_entry("Text entered", "User entered some text");

    write_to_file();

    read_from_file();

    return 0;
}