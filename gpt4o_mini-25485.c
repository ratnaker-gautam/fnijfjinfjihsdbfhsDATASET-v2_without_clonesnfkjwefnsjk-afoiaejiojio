//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#define LOG_FILE "event.log"
#define MAX_EVENTS 100
#define EVENT_SIZE 256

typedef struct {
    char *eventName;
    char *timestamp;
} Event;

Event eventQueue[MAX_EVENTS];
int eventCount = 0;
pthread_mutex_t lock;

void logEvent(const char *eventName) {
    pthread_mutex_lock(&lock);
    if (eventCount < MAX_EVENTS) {
        time_t now = time(NULL);
        struct tm *t = localtime(&now);
        eventQueue[eventCount].eventName = strdup(eventName);
        eventQueue[eventCount].timestamp = (char *)malloc(20);
        strftime(eventQueue[eventCount].timestamp, 20, "%Y-%m-%d %H:%M:%S", t);
        eventCount++;
    } else {
        fprintf(stderr, "Event log full. Cannot log more events.\n");
    }
    pthread_mutex_unlock(&lock);
}

void *eventHandler(void *arg) {
    FILE *fp;
    while (1) {
        sleep(2); // Simulating delay before writing to log
        pthread_mutex_lock(&lock);
        if (eventCount > 0) {
            fp = fopen(LOG_FILE, "a");
            if (fp != NULL) {
                for (int i = 0; i < eventCount; i++) {
                    fprintf(fp, "[%s] %s\n", eventQueue[i].timestamp, eventQueue[i].eventName);
                    free(eventQueue[i].timestamp);
                    free(eventQueue[i].eventName);
                }
                fclose(fp);
                eventCount = 0; // Reset the event count after logging
            } else {
                fprintf(stderr, "Unable to open log file: %s\n", LOG_FILE);
            }
        }
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

void initializeLogger() {
    pthread_mutex_init(&lock, NULL);
    pthread_t thread;
    pthread_create(&thread, NULL, eventHandler, NULL);
    pthread_detach(thread);
}

void triggerEvent(const char *eventName) {
    logEvent(eventName);
}

int main() {
    initializeLogger();
    
    // Simulating application workload
    triggerEvent("Application Started");
    sleep(1);
    
    triggerEvent("User Login Attempt: user@example.com");
    sleep(2);
    
    triggerEvent("File Uploaded: report.pdf");
    sleep(1);
    
    triggerEvent("User Logout: user@example.com");
    sleep(2);
    
    triggerEvent("Application Closed");
    
    // Keeping the application alive to allow for handling of events
    sleep(10);
    
    return 0;
}