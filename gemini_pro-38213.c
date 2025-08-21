//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <syslog.h>
#include <errno.h>

// Define the log file path
#define LOG_FILE "/var/log/my_app.log"

// Define the log levels
#define LOG_EMERG  0   // System is unusable
#define LOG_ALERT  1   // Action must be taken immediately
#define LOG_CRIT   2   // Critical conditions
#define LOG_ERR    3   // Errors
#define LOG_WARNING 4   // Warnings
#define LOG_NOTICE 5   // Normal but significant condition
#define LOG_INFO   6   // Informational
#define LOG_DEBUG  7   // Debug-level messages

// Define the maximum length of a log message
#define LOG_MAX_LEN 1024

// Define the log file descriptor
int log_fd = -1;

// Open the log file
int open_log(void)
{
    // Open the log file
    log_fd = open(LOG_FILE, O_WRONLY | O_APPEND | O_CREAT, 0644);
    if (log_fd == -1) {
        perror("open_log");
        return -1;
    }

    return 0;
}

// Close the log file
void close_log(void)
{
    // Close the log file
    if (log_fd != -1) {
        close(log_fd);
        log_fd = -1;
    }
}

// Write a log message to the file
int write_log(int level, const char *fmt, ...)
{
    // Validate the log level
    if (level < LOG_EMERG || level > LOG_DEBUG) {
        errno = EINVAL;
        return -1;
    }

    // Get the current time
    time_t now = time(NULL);

    // Format the log message
    char buf[LOG_MAX_LEN];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, LOG_MAX_LEN, fmt, args);
    va_end(args);

    // Write the log message to the file
    int len = snprintf(buf, LOG_MAX_LEN, "%s [%d]: %s\n", ctime(&now), level, buf);
    if (len < 0) {
        perror("snprintf");
        return -1;
    }

    if (write(log_fd, buf, len) != len) {
        perror("write");
        return -1;
    }

    return 0;
}

// Log a message to the system logger
int syslog_log(int level, const char *fmt, ...)
{
    // Validate the log level
    if (level < LOG_EMERG || level > LOG_DEBUG) {
        errno = EINVAL;
        return -1;
    }

    // Format the log message
    char buf[LOG_MAX_LEN];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, LOG_MAX_LEN, fmt, args);
    va_end(args);

    // Log the message to the system logger
    syslog(level, "%s", buf);

    return 0;
}

// Main function
int main(int argc, char **argv)
{
    // Open the log file
    if (open_log() != 0) {
        return EXIT_FAILURE;
    }

    // Write a log message to the file
    if (write_log(LOG_INFO, "Application started") != 0) {
        return EXIT_FAILURE;
    }

    // Log a message to the system logger
    if (syslog_log(LOG_WARNING, "A warning occurred") != 0) {
        return EXIT_FAILURE;
    }

    // Close the log file
    close_log();

    return EXIT_SUCCESS;
}