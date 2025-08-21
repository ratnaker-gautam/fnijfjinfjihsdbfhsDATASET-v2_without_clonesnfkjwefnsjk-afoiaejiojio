//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <syslog.h>
#include <time.h>

#define LOG_FILE "/var/log/myimaginalog.log"
#define LOG_PRIORITY (LOG_INFO)

struct LogMessage {
    char timestamp[30];
    int priority;
    char message[100];
};

void createLogEntry(struct LogMessage *logEntry, int priority, char *message) {
    time_t now;
    struct tm *localTime;

    now = time(NULL);
    localTime = localtime(&now);

    strftime(logEntry->timestamp, 30, "%Y-%m-%d %H:%M:%S", localTime);
    strcpy(logEntry->message, message);
    logEntry->priority = priority;
}

void writeLogToFile(struct LogMessage *logEntry) {
    FILE *logFile;

    logFile = fopen(LOG_FILE, "a");

    if (logFile == NULL) {
        syslog(LOG_ERR, "Failed to open log file for writing.");
        return;
    }

    fprintf(logFile, "[%s] [%d] %s\n", logEntry->timestamp, logEntry->priority, logEntry->message);
    fclose(logFile);
}

void syslogMessage(int priority, char *message) {
    struct LogMessage logEntry;

    createLogEntry(&logEntry, priority, message);
    writeLogToFile(&logEntry);
    syslog(priority, "%s", message);
}

int main() {
    char *greetingMessage = "My imaginative C System event logger has started!";

    syslogMessage(LOG_INFO, greetingMessage);
    sleep(5);

    char *errorMessage = "An error has occurred.";

    syslogMessage(LOG_ERR, errorMessage);

    return 0;
}