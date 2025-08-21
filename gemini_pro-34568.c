//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: artistic
#include <syslog.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

// Define our own custom facility for the logger
#define MY_FACILITY LOG_LOCAL0

// Define the log levels we want to use
#define LOG_DEBUG 0
#define LOG_INFO  1
#define LOG_WARN  2
#define LOG_ERROR 3
#define LOG_FATAL 4

// Define our custom log function
void my_log(int level, const char *format, ...) {
    // Open the system log
    openlog("my_app", LOG_PID, MY_FACILITY);

    // Set the log level
    setlogmask(LOG_UPTO(level));

    // Create a variable argument list
    va_list ap;
    va_start(ap, format);

    // Log the message
    vsyslog(level, format, ap);

    // Close the system log
    closelog();
}

// Define a macro for each log level
#define DEBUG(format, ...) my_log(LOG_DEBUG, format, ##__VA_ARGS__)
#define INFO(format, ...)  my_log(LOG_INFO,  format, ##__VA_ARGS__)
#define WARN(format, ...)  my_log(LOG_WARN,  format, ##__VA_ARGS__)
#define ERROR(format, ...) my_log(LOG_ERROR, format, ##__VA_ARGS__)
#define FATAL(format, ...) my_log(LOG_FATAL, format, ##__VA_ARGS__)

int main(void) {
    // Log a message at each level
    DEBUG("This is a debug message");
    INFO("This is an info message");
    WARN("This is a warn message");
    ERROR("This is an error message");
    FATAL("This is a fatal message");

    return 0;
}