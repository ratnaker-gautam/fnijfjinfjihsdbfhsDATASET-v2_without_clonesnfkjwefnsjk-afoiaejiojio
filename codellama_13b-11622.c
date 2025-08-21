//Code Llama-13B DATASET v1.0 Category: System event logger ; Style: thoughtful
/*
 *  unique_event_logger.c
 *  A unique C System event logger example program
 *
 *  Created by [Your Name] on [Date]
 *  Copyright (c) [Year] [Your Name]. All rights reserved.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BUF_SIZE 1024

typedef struct {
    char *event_type;
    char *event_description;
    char *event_details;
    time_t event_time;
} event_t;

void log_event(event_t *event) {
    FILE *fp = fopen("event_log.txt", "a");
    if (fp == NULL) {
        perror("Failed to open event_log.txt");
        exit(1);
    }

    fprintf(fp, "[%s] %s: %s\n", event->event_type, event->event_description, event->event_details);
    fclose(fp);
}

int main(void) {
    event_t event;
    event.event_type = "INFO";
    event.event_description = "System started";
    event.event_details = "The system has been started successfully";
    event.event_time = time(NULL);

    log_event(&event);

    event.event_type = "ERROR";
    event.event_description = "Invalid input";
    event.event_details = "An invalid input was entered by the user";
    event.event_time = time(NULL);

    log_event(&event);

    event.event_type = "WARNING";
    event.event_description = "High memory usage";
    event.event_details = "The system is running low on memory";
    event.event_time = time(NULL);

    log_event(&event);

    return 0;
}