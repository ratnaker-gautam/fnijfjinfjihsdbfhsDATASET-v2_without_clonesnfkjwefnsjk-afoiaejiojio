//LLAMA2-13B DATASET v1.0 Category: System event logger ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <syslog.h>

#define MAX_EVENT_LENGTH 1024
#define MAX_LOG_FILES 10

struct event {
    time_t timestamp;
    char type;
    char message[MAX_EVENT_LENGTH];
};

static void log_event(struct event *event) {
    char timestamp_str[20];
    char message_str[MAX_EVENT_LENGTH * 2];
    struct tm *tm;

    tm = localtime(&event->timestamp);
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", tm);
    strcpy(message_str, event->message);

    syslog(LOG_NOTICE, "%s: %s", timestamp_str, message_str);
}

int main(void) {
    struct event event;

    while (1) {
        // Read event from user
        printf("Enter event (type 'q' to quit): ");
        fgets(event.message, MAX_EVENT_LENGTH, stdin);
        event.type = getchar();

        // Check if user entered 'q'
        if (event.type == 'q') {
            break;
        }

        // Log event
        log_event(&event);

        // Wait for 1 second before logging next event
        sleep(1);
    }

    return 0;
}