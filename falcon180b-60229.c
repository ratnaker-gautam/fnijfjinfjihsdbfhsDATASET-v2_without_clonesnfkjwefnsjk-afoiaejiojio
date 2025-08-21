//Falcon-180B DATASET v1.0 Category: System event logger ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 1024
#define MAX_EVENT_SIZE 256

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

void log_event(const char* event_str) {
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    char timestamp_str[20];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", tm);

    printf("Event: %s at %s\n", event_str, timestamp_str);
}

int main() {
    char buffer[MAX_SIZE];
    int buffer_pos = 0;
    Event event;

    FILE* fp = fopen("event_log.txt", "a");
    if (fp == NULL) {
        printf("Error opening event_log.txt\n");
        return 1;
    }

    while (fgets(buffer + buffer_pos, MAX_SIZE - buffer_pos, stdin)!= NULL) {
        if (strlen(buffer) >= MAX_SIZE) {
            printf("Input too long\n");
            break;
        }

        if (buffer[buffer_pos] == '\n') {
            buffer[buffer_pos] = '\0';
            log_event(buffer);
            fprintf(fp, "%s\n", buffer);
            buffer_pos = 0;
        } else {
            buffer_pos += strlen(buffer);
        }
    }

    fclose(fp);
    return 0;
}