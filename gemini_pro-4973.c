//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: expert-level
#include <stdlib.h>
#include <stdio.h>

#ifdef _WIN32
    #include <windows.h>
    #define EVENT_LOGGER_NAME "My Application Log"
#else
    #include <syslog.h>
    #define EVENT_LOGGER_NAME "my_app_log"
#endif

#define EVENT_LOGGER_FACILITY LOG_DAEMON

// Log entry severities
#define EVENT_LOGGER_DEBUG 1
#define EVENT_LOGGER_INFO 2
#define EVENT_LOGGER_NOTICE 3
#define EVENT_LOGGER_WARNING 4
#define EVENT_LOGGER_ERROR 5
#define EVENT_LOGGER_CRITICAL 6
#define EVENT_LOGGER_ALERT 7
#define EVENT_LOGGER_EMERGENCY 8

// Function to write an event log entry
void write_event_log_entry(int severity, const char *message)
{
    #ifdef _WIN32
        // Open the event log
        HANDLE hEventLog = RegisterEventSource(NULL, EVENT_LOGGER_NAME);
        if (hEventLog == NULL)
        {
            fprintf(stderr, "Error opening event log: %d\n", GetLastError());
            return;
        }

        // Write the event log entry
        if (!ReportEvent(hEventLog, severity, EVENT_LOGGER_FACILITY, 0, NULL, 1, 0, &message, NULL))
        {
            fprintf(stderr, "Error writing event log entry: %d\n", GetLastError());
            DeregisterEventSource(hEventLog);
            return;
        }

        // Close the event log
        DeregisterEventSource(hEventLog);
    #else
        // Open the syslog
        openlog(EVENT_LOGGER_NAME, LOG_PID | LOG_NDELAY, EVENT_LOGGER_FACILITY);

        // Write the syslog entry
        switch (severity)
        {
        case EVENT_LOGGER_DEBUG:
            syslog(LOG_DEBUG, "%s", message);
            break;
        case EVENT_LOGGER_INFO:
            syslog(LOG_INFO, "%s", message);
            break;
        case EVENT_LOGGER_NOTICE:
            syslog(LOG_NOTICE, "%s", message);
            break;
        case EVENT_LOGGER_WARNING:
            syslog(LOG_WARNING, "%s", message);
            break;
        case EVENT_LOGGER_ERROR:
            syslog(LOG_ERR, "%s", message);
            break;
        case EVENT_LOGGER_CRITICAL:
            syslog(LOG_CRIT, "%s", message);
            break;
        case EVENT_LOGGER_ALERT:
            syslog(LOG_ALERT, "%s", message);
            break;
        case EVENT_LOGGER_EMERGENCY:
            syslog(LOG_EMERG, "%s", message);
            break;
        default:
            syslog(LOG_INFO, "%s", message);
            break;
        }

        // Close the syslog
        closelog();
    #endif
}

// Main function
int main()
{
    // Write a debug event log entry
    write_event_log_entry(EVENT_LOGGER_DEBUG, "This is a debug message");

    // Write an info event log entry
    write_event_log_entry(EVENT_LOGGER_INFO, "This is an info message");

    // Write a notice event log entry
    write_event_log_entry(EVENT_LOGGER_NOTICE, "This is a notice message");

    // Write a warning event log entry
    write_event_log_entry(EVENT_LOGGER_WARNING, "This is a warning message");

    // Write an error event log entry
    write_event_log_entry(EVENT_LOGGER_ERROR, "This is an error message");

    // Write a critical event log entry
    write_event_log_entry(EVENT_LOGGER_CRITICAL, "This is a critical message");

    // Write an alert event log entry
    write_event_log_entry(EVENT_LOGGER_ALERT, "This is an alert message");

    // Write an emergency event log entry
    write_event_log_entry(EVENT_LOGGER_EMERGENCY, "This is an emergency message");

    return 0;
}