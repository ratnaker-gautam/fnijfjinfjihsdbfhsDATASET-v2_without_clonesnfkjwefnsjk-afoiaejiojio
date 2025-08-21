//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <syslog.h>
#include <time.h>
#include <unistd.h>

#define SYSLOG_IDENT "custom-event-logger"

int custom_log(int priority, const char *message) {
    char timestamp[32];
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm);

    openlog(SYSLOG_IDENT, LOG_PID | LOG_NDELAY, LOG_USER);
    syslog(priority, "%s %s", timestamp, message);
    closelog();
    return 0;
}

typedef enum {
    EVENT_INFO,
    EVENT_WARNING,
    EVENT_ERROR,
} event_severity;

void log_event(event_severity severity, const char *component, const char *message) {
    const char *severity_string;
    switch (severity) {
        case EVENT_INFO:
            severity_string = "INFO";
            break;
        case EVENT_WARNING:
            severity_string = "WARNING";
            break;
        case EVENT_ERROR:
            severity_string = "ERROR";
            break;
    }
    char log_message[512];
    sprintf(log_message, "%s: %s: %s", severity_string, component, message);
    custom_log(LOG_USER | severity, log_message);
}

int main() {
    log_event(EVENT_INFO, "Startup", "Application started successfully");

    sleep(10);

    log_event(EVENT_WARNING, "Network", "Network connection lost");

    sleep(10);

    log_event(EVENT_ERROR, "Database", "Database connection failed");

    return 0;
}