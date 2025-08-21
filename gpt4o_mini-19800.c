//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/sysinfo.h>
#include <unistd.h>

// Define log file name
#define LOG_FILE "event_log.txt"

// Function to get current time as a string
char* get_current_time() {
    time_t rawtime;
    struct tm* timeinfo;
    char* buffer = malloc(30);

    time(&rawtime);
    timeinfo = localtime(&rawtime);
    strftime(buffer, 30, "%Y-%m-%d %H:%M:%S", timeinfo);

    return buffer;
}

// Function to log an event
void log_event(const char* event) {
    FILE* file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Could not open log file");
        return;
    }

    char* time_str = get_current_time();
    fprintf(file, "[%s] %s\n", time_str, event);
    free(time_str);
    fclose(file);
}

// Function to log system memory usage
void log_memory_usage() {
    struct sysinfo memInfo;
    sysinfo(&memInfo);
    
    char message[100];
    snprintf(message, sizeof(message), "Memory Usage: Total: %lu MB, Free: %lu MB", 
             memInfo.totalram / 1024 / 1024,
             memInfo.freeram / 1024 / 1024);
             
    log_event(message);
}

// Function to introspect and log its own execution status
void log_self_status() {
    log_event("Event Logger started.");
    log_memory_usage();
}

// Function to stop the logger
void log_stop() {
    log_event("Event Logger stopped.");
}

// Main function to run the logger
int main() {
    log_self_status();

    for (int i = 0; i < 5; i++) {
        char message[50];
        snprintf(message, sizeof(message), "Event %d occurred.", i + 1);
        log_event(message);
        log_memory_usage();
        sleep(2); // Sleep for 2 seconds before the next event
    }

    log_stop();
    return 0;
}