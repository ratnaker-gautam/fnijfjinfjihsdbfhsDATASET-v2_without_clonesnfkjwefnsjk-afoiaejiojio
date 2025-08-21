//Falcon-180B DATASET v1.0 Category: System event logger ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define LOG_FILE_NAME "syslog.txt"
#define MAX_LOG_ENTRIES 100

typedef struct {
    time_t timestamp;
    char message[80];
} LogEntry;

void log_message(const char* message) {
    LogEntry entry;
    time(&entry.timestamp);
    strcpy(entry.message, message);

    FILE* logFile = fopen(LOG_FILE_NAME, "a");
    if (logFile == NULL) {
        perror("Error opening log file");
        exit(1);
    }

    fprintf(logFile, "%s - %s\n", ctime(&entry.timestamp), entry.message);
    fclose(logFile);
}

void main() {
    int logFileDescriptor;
    struct stat fileStatus;

    logFileDescriptor = open(LOG_FILE_NAME, O_RDWR | O_CREAT | O_APPEND, 0644);
    if (logFileDescriptor == -1) {
        perror("Error creating log file");
        exit(1);
    }

    if (fstat(logFileDescriptor, &fileStatus) == -1) {
        perror("Error getting log file status");
        exit(1);
    }

    if (fileStatus.st_size >= (MAX_LOG_ENTRIES * 80)) {
        truncate(LOG_FILE_NAME, 0);
    }

    log_message("System started");

    while (1) {
        sleep(1);
        log_message("System is running");
    }

    close(logFileDescriptor);
}