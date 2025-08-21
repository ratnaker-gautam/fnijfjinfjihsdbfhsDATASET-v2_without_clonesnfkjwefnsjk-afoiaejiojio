//Falcon-180B DATASET v1.0 Category: System event logger ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LOG_SIZE 1024
#define LOG_FILE "event_log.txt"

typedef struct {
    time_t timestamp;
    char message[MAX_LOG_SIZE];
} log_entry_t;

log_entry_t log[MAX_LOG_SIZE];
int log_index = 0;

void log_event(char* message) {
    time_t now = time(NULL);
    strftime(log[log_index].message, MAX_LOG_SIZE, "%Y-%m-%d %H:%M:%S ", localtime(&now));
    strcat(log[log_index].message, message);
    log_index++;
    if(log_index == MAX_LOG_SIZE) {
        log_index = 0;
    }
}

int main() {
    int fd;
    FILE* fp;
    int i;
    char* line;
    size_t len = 0;
    ssize_t read;

    // Open the log file
    fd = open(LOG_FILE, O_RDONLY);
    if(fd == -1) {
        printf("Error opening log file.\n");
        exit(1);
    }

    // Read the log file
    fp = fdopen(fd, "r");
    if(fp == NULL) {
        printf("Error fdopen.\n");
        exit(1);
    }

    while((read = getline(&line, &len, fp))!= -1) {
        printf("%s", line);
    }

    // Close the log file
    fclose(fp);
    close(fd);

    // Log an event
    log_event("Program started");

    // Write the log to the file
    fd = open(LOG_FILE, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if(fd == -1) {
        printf("Error opening log file for writing.\n");
        exit(1);
    }

    for(i = 0; i < log_index; i++) {
        write(fd, log[i].message, strlen(log[i].message));
        write(fd, "\n", 1);
    }

    close(fd);

    return 0;
}