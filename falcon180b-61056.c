//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>

#define MAX_EVENT_SIZE 1024
#define MAX_LOG_FILES 10
#define LOG_FILE_EXTENSION ".log"

typedef struct {
    char filename[MAX_LOG_FILES][20];
    FILE *file[MAX_LOG_FILES];
    int current_file;
} LOGGER;

void init_logger(LOGGER *logger) {
    int i;
    for(i=0; i<MAX_LOG_FILES; i++) {
        strcpy(logger->filename[i], "logfile");
        strcat(logger->filename[i], i+1);
        strcat(logger->filename[i], LOG_FILE_EXTENSION);
        logger->file[i] = fopen(logger->filename[i], "a");
        if(logger->file[i] == NULL) {
            printf("Error opening log file %s\n", logger->filename[i]);
            exit(1);
        }
    }
    logger->current_file = 0;
}

void log_event(LOGGER *logger, char *event) {
    time_t now = time(NULL);
    struct tm *tm_now = localtime(&now);
    char timestamp[80];
    strftime(timestamp, 80, "%Y-%m-%d %H:%M:%S", tm_now);
    fprintf(logger->file[logger->current_file], "%s: %s\n", timestamp, event);
}

void rotate_log_file(LOGGER *logger) {
    fclose(logger->file[logger->current_file]);
    logger->current_file = (logger->current_file + 1) % MAX_LOG_FILES;
    logger->file[logger->current_file] = fopen(logger->filename[logger->current_file], "a");
    if(logger->file[logger->current_file] == NULL) {
        printf("Error opening log file %s\n", logger->filename[logger->current_file]);
        exit(1);
    }
}

int main() {
    LOGGER logger;
    init_logger(&logger);

    while(1) {
        char input[MAX_EVENT_SIZE];
        printf("Enter an event to log: ");
        fgets(input, MAX_EVENT_SIZE, stdin);
        log_event(&logger, input);
        if(logger.current_file >= MAX_LOG_FILES - 1) {
            rotate_log_file(&logger);
        }
    }

    return 0;
}