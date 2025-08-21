//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <syslog.h>
#include <stdarg.h>

// Defines the facility and priority levels for syslog messages.
#define FACILITY LOG_USER
#define PRIORITY LOG_NOTICE

// Defines the maximum length of a single log message.
#define MAX_LOG_MSG_LEN 1024

// Defines the maximum number of log messages to store in the buffer.
#define MAX_LOG_BUF_SIZE 1024

// Declares a buffer to store log messages.
char log_buf[MAX_LOG_BUF_SIZE][MAX_LOG_MSG_LEN];

// Declares a pointer to the current position in the log buffer.
char *log_buf_ptr = log_buf[0];

// Logs a message to the system event log.
void log_event(const char *fmt, ...)
{
    // Initializes the variable argument list.
    va_list args;
    va_start(args, fmt);

    // Formats the log message and stores it in the buffer.
    vsnprintf(log_buf_ptr, MAX_LOG_MSG_LEN, fmt, args);

    // Updates the pointer to the current position in the buffer.
    log_buf_ptr += strlen(log_buf_ptr) + 1;

    // If the buffer is full, wraps around to the beginning.
    if (log_buf_ptr >= &log_buf[MAX_LOG_BUF_SIZE][0])
        log_buf_ptr = log_buf[0];

    // Logs the message to the system event log.
    syslog(PRIORITY | FACILITY, "%s", log_buf_ptr);

    // Finalizes the variable argument list.
    va_end(args);
}

// Main function.
int main()
{
    // Initializes the system event logger.
    openlog("my_app", LOG_CONS | LOG_PID, FACILITY);

    // Logs a series of messages to the event logger.
    log_event("Application started.");
    log_event("Processing input data.");
    log_event("Generating output report.");
    log_event("Application terminated.");

    // Closes the system event logger.
    closelog();

    return 0;
}