//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <time.h>
#include <syslog.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

// Our happy logger function
void happy_log(int priority, const char *format, ...) {
    // Open the syslog if not yet open
    openlog("happy_logger", LOG_PID, LOG_USER);

    // Get the current time
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);

    // Format the timestamp
    char timestamp[32];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm);

    // Format the message
    va_list args;
    va_start(args, format);
    char message[1024];
    vsnprintf(message, sizeof(message), format, args);
    va_end(args);

    // Log the message
    syslog(priority, "[%s] %s", timestamp, message);

    // Close the syslog
    closelog();
}

// Our main function
int main() {
    // Log a happy message
    happy_log(LOG_INFO, "I'm so happy to be logging!");

    // Log a very happy message
    happy_log(LOG_NOTICE, "This is the best day ever!");

    // Log a super happy message
    happy_log(LOG_WARNING, "I'm so happy I could burst!");

    // Log an extremely happy message
    happy_log(LOG_ERR, "I'm so happy I'm going to explode with joy!");

    // Log a ridiculously happy message
    happy_log(LOG_CRIT, "I'm so happy I'm going to break the internet with my happiness!");

    // Log a ridiculously happy message via syslog(3)
    syslog(LOG_EMERG, "I'm so happy I'm going to break the universe with my happiness!");

    return 0;
}