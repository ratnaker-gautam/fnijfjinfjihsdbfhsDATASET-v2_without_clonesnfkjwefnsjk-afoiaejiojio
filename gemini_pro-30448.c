//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdarg.h>
#include <pthread.h>

#define EVENT_BUFFER_SIZE 1024
#define MAX_EVENTS 1000
#define EVENT_PRIORITY_HIGH 1
#define EVENT_PRIORITY_MEDIUM 2
#define EVENT_PRIORITY_LOW 3

typedef struct event_t {
    time_t timestamp;
    int priority;
    char message[EVENT_BUFFER_SIZE];
} event_t;

event_t event_buffer[MAX_EVENTS];
int event_count = 0;
pthread_mutex_t event_mutex = PTHREAD_MUTEX_INITIALIZER;

void event_log(int priority, const char *format, ...) {
    va_list args;

    pthread_mutex_lock(&event_mutex);

    if (event_count >= MAX_EVENTS) {
        pthread_mutex_unlock(&event_mutex);
        return;
    }

    event_buffer[event_count].timestamp = time(NULL);
    event_buffer[event_count].priority = priority;

    va_start(args, format);
    vsnprintf(event_buffer[event_count].message, EVENT_BUFFER_SIZE, format, args);
    va_end(args);

    event_count++;

    pthread_mutex_unlock(&event_mutex);
}

void event_print(event_t *event) {
    printf("[%s] [%d] %s\n", ctime(&event->timestamp), event->priority, event->message);
}

int main() {
    event_log(EVENT_PRIORITY_HIGH, "System startup");
    event_log(EVENT_PRIORITY_MEDIUM, "User %s logged in", "johndoe");
    event_log(EVENT_PRIORITY_LOW, "File %s opened", "/tmp/test.txt");

    for (int i = 0; i < event_count; i++) {
        event_print(&event_buffer[i]);
    }

    return 0;
}