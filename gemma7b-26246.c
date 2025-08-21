//Gemma-7B DATASET v1.0 Category: System event logger ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1024

typedef struct Logger {
    char **log;
    int size;
    int head;
    int tail;
} Logger;

Logger *createLogger() {
    Logger *logger = (Logger *)malloc(sizeof(Logger));
    logger->log = (char **)malloc(MAX_LOG_SIZE * sizeof(char *));
    logger->size = MAX_LOG_SIZE;
    logger->head = 0;
    logger->tail = -1;

    return logger;
}

void logEvent(Logger *logger, char *event, int severity) {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);

    char timestamp[100];
    strftime(timestamp, 100, "%Y-%m-%d %H:%M:%S", tm);

    char event_msg[256];
    snprintf(event_msg, 256, "%s - %s - %s", timestamp, event, severity);

    logger->log[logger->tail] = strdup(event_msg);
    logger->tail = (logger->tail + 1) % logger->size;

    if (logger->head == logger->tail) {
        // Log full, need to rotate
        rotateLog(logger);
    }
}

void rotateLog(Logger *logger) {
    // Free old log and allocate new log
    free(logger->log);
    logger->log = (char **)malloc(MAX_LOG_SIZE * sizeof(char *));

    // Reset head and tail
    logger->head = 0;
    logger->tail = -1;
}

int main() {
    Logger *logger = createLogger();

    logEvent(logger, "User logged in", 1);
    logEvent(logger, "User purchased item", 2);
    logEvent(logger, "User clicked on advertisement", 3);

    rotateLog(logger);

    for (int i = 0; i < logger->size; i++) {
        printf("%s\n", logger->log[i]);
    }

    return 0;
}