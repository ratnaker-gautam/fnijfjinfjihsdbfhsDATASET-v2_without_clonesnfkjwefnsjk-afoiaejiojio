//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define LOG_FILE "event_log.txt"

typedef struct {
    char log_entries[MAX_LOG_ENTRIES][256];
    int entry_count;
    pthread_mutex_t mutex;
} EventLog;

EventLog event_log;

void* logger_thread(void* arg) {
    FILE *file;
    
    while (1) {
        pthread_mutex_lock(&event_log.mutex);
        
        if (event_log.entry_count > 0) {
            file = fopen(LOG_FILE, "a");
            if (file == NULL) {
                perror("Unable to open log file");
                pthread_mutex_unlock(&event_log.mutex);
                continue;
            }
            
            for (int i = 0; i < event_log.entry_count; i++) {
                fprintf(file, "%s\n", event_log.log_entries[i]);
            }
            event_log.entry_count = 0;
            fclose(file);
        }
        
        pthread_mutex_unlock(&event_log.mutex);
        sleep(1); // Sleep for a short duration to prevent busy waiting
    }
    return NULL;
}

void log_event(const char* event) {
    pthread_mutex_lock(&event_log.mutex);
    
    if (event_log.entry_count < MAX_LOG_ENTRIES) {
        strncpy(event_log.log_entries[event_log.entry_count], event, 255);
        event_log.log_entries[event_log.entry_count][255] = '\0'; // null terminate
        event_log.entry_count++;
    } else {
        fprintf(stderr, "Log full, could not log: %s\n", event);
    }
    
    pthread_mutex_unlock(&event_log.mutex);
}

void handle_signal(int signum) {
    char log_entry[256];
    snprintf(log_entry, sizeof(log_entry), "Received signal %d", signum);
    log_event(log_entry);
}

void monitor_time_changes() {
    char log_entry[256];
    time_t last_time = time(NULL);
    
    while (1) {
        sleep(5); // Check every 5 seconds
        time_t current_time = time(NULL);
        
        if (current_time != last_time) {
            snprintf(log_entry, sizeof(log_entry), "System time changed: %s", ctime(&current_time));
            log_event(log_entry);
            last_time = current_time;
        }
    }
}

int main() {
    event_log.entry_count = 0;
    pthread_mutex_init(&event_log.mutex, NULL);
    
    pthread_t logger_tid;
    pthread_create(&logger_tid, NULL, logger_thread, NULL);
    
    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);
    signal(SIGHUP, handle_signal);
    
    printf("Starting event logger. Press Ctrl+C to exit.\n");
    
    monitor_time_changes();
    
    // Clean up resources (though this won't be reached in this example)
    pthread_cancel(logger_tid);
    pthread_join(logger_tid, NULL);
    pthread_mutex_destroy(&event_log.mutex);
    
    return 0;
}