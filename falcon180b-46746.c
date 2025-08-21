//Falcon-180B DATASET v1.0 Category: System event logger ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAX_LOG_FILE_SIZE (1024 * 1024) // 1 MB
#define MAX_LOG_ENTRY_SIZE 512
#define LOG_FILE_NAME "system.log"

typedef struct {
    time_t timestamp;
    char message[MAX_LOG_ENTRY_SIZE];
} LogEntry;

FILE *logFile = NULL;
char logFilePath[256];
int logFileSize = 0;

void initLogFile() {
    strcpy(logFilePath, LOG_FILE_NAME);
    logFile = fopen(logFilePath, "a+");

    if (logFile == NULL) {
        printf("Error opening log file: %s\n", strerror(errno));
        exit(1);
    }

    struct stat fileStat;
    if (fstat(fileno(logFile), &fileStat) == -1) {
        printf("Error getting file size: %s\n", strerror(errno));
        exit(1);
    }

    logFileSize = fileStat.st_size;
}

void writeLogEntry(const char *message) {
    if (logFileSize >= MAX_LOG_FILE_SIZE) {
        printf("Log file reached maximum size, truncating...\n");
        ftruncate(fileno(logFile), 0);
        logFileSize = 0;
    }

    LogEntry entry;
    strncpy(entry.message, message, MAX_LOG_ENTRY_SIZE - 1);
    entry.message[MAX_LOG_ENTRY_SIZE - 1] = '\0';

    time_t currentTime = time(NULL);
    strftime(entry.timestamp, sizeof(entry.timestamp), "%Y-%m-%d %H:%M:%S", localtime(&currentTime));

    fprintf(logFile, "%s - %s\n", entry.timestamp, entry.message);

    logFileSize += strlen(entry.message) + 1;
}

int main() {
    initLogFile();

    writeLogEntry("System started");

    while (1) {
        sleep(1);
        writeLogEntry("Heartbeat");
    }

    return 0;
}