//Falcon-180B DATASET v1.0 Category: System event logger ; Style: imaginative
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<time.h>
#include<sys/timeb.h>
#include<sys/stat.h>

#define MAX_LINE_SIZE 4096
#define LOG_FILE "event_log.txt"
#define MAX_LOG_SIZE (1024*1024)
#define MAX_EVENTS 1000

typedef struct {
    char message[MAX_LINE_SIZE];
    struct tm timestamp;
} LogEvent;

int numEvents = 0;
LogEvent logEvents[MAX_EVENTS];
FILE *logFile;

void openLogFile() {
    logFile = fopen(LOG_FILE, "a+");
    if (logFile == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }
    if (ftell(logFile) >= MAX_LOG_SIZE) {
        printf("Log file size limit reached.\n");
        fclose(logFile);
        remove(LOG_FILE);
        logFile = fopen(LOG_FILE, "a+");
    }
}

void closeLogFile() {
    fclose(logFile);
}

void logEvent(char *message) {
    if (numEvents >= MAX_EVENTS) {
        printf("Event log full.\n");
        return;
    }
    LogEvent event;
    strcpy(event.message, message);
    time_t now = time(NULL);
    localtime_r(&now, &event.timestamp);
    fprintf(logFile, "%s - %s\n", ctime(&now), message);
    numEvents++;
}

void printEventLog() {
    if (numEvents == 0) {
        printf("No events logged.\n");
        return;
    }
    printf("Event log:\n");
    for (int i = 0; i < numEvents; i++) {
        printf("%s\n", logEvents[i].message);
    }
}

int main() {
    openLogFile();
    printf("Welcome to the event logger!\n");
    char input[MAX_LINE_SIZE];
    while (fgets(input, MAX_LINE_SIZE, stdin)!= NULL) {
        if (strlen(input) > 1 && input[0]!= '#') {
            logEvent(input);
        }
    }
    closeLogFile();
    printEventLog();
    return 0;
}