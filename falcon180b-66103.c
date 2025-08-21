//Falcon-180B DATASET v1.0 Category: System event logger ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>

#define MAX_LOG_SIZE 1024
#define LOG_FILE_NAME "event_log.txt"

char log_file_path[1024];

void init_log_file() {
    strcpy(log_file_path, "./");
    strcat(log_file_path, LOG_FILE_NAME);
    FILE* log_file = fopen(log_file_path, "w");
    if (log_file == NULL) {
        printf("Error: Failed to open log file.\n");
        exit(1);
    }
    fclose(log_file);
}

void write_log_entry(char* event) {
    time_t current_time;
    struct tm* time_info;
    char timestamp[26];
    time(&current_time);
    time_info = localtime(&current_time);
    strftime(timestamp, 26, "%Y-%m-%d %H:%M:%S", time_info);

    FILE* log_file = fopen(log_file_path, "a");
    if (log_file == NULL) {
        printf("Error: Failed to open log file.\n");
        exit(1);
    }

    fprintf(log_file, "%s - %s\n", timestamp, event);
    fclose(log_file);
}

int main() {
    init_log_file();

    int i;
    for (i = 0; i < 10000; i++) {
        char event[128];
        sprintf(event, "Event %d", i);
        write_log_entry(event);
        printf("%s\n", event);
    }

    return 0;
}