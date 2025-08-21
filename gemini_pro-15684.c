//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef __linux__
#include <sys/syscall.h>
#include <sys/types.h>
#elif defined __APPLE__
#include <CoreServices/CoreServices.h>
#elif defined _WIN32
#include <windows.h>
#endif

#define MAX_EVENT_SIZE 1024

typedef enum {
    EVENT_INFO,
    EVENT_WARNING,
    EVENT_ERROR,
    EVENT_DEBUG
} event_level;

static void log_event(event_level level, const char *msg) {
#ifdef __linux__
    syslog(level, "%s", msg);
#elif defined __APPLE__
    CFStringRef str = CFStringCreateWithCStringNoCopy(kCFAllocatorDefault, msg, kCFStringEncodingUTF8, kCFAllocatorNull);
    CFStringRef level_str;
    switch (level) {
        case EVENT_INFO:
            level_str = CFSTR("INFO");
            break;
        case EVENT_WARNING:
            level_str = CFSTR("WARNING");
            break;
        case EVENT_ERROR:
            level_str = CFSTR("ERROR");
            break;
        case EVENT_DEBUG:
            level_str = CFSTR("DEBUG");
            break;
    }
    CFLog(kCFLogLevelDefault, level_str, str);
    CFRelease(str);
#elif defined _WIN32
    int type;
    switch (level) {
        case EVENT_INFO:
            type = EVENTLOG_INFORMATION_TYPE;
            break;
        case EVENT_WARNING:
            type = EVENTLOG_WARNING_TYPE;
            break;
        case EVENT_ERROR:
            type = EVENTLOG_ERROR_TYPE;
            break;
        case EVENT_DEBUG:
            type = EVENTLOG_INFORMATION_TYPE; // Debug events are logged as info events in Windows
            break;
    }
    HANDLE h_event_log = RegisterEventSource(NULL, "MyEventLog");
    if (h_event_log) {
        const char *event_data = msg;
        ReportEvent(h_event_log, type, 0, 0, NULL, 1, 0, &event_data, NULL);
        DeregisterEventSource(h_event_log);
    }
#endif
}

int main(int argc, char **argv) {
    log_event(EVENT_INFO, "Starting program");
    log_event(EVENT_WARNING, "Warning message");
    log_event(EVENT_ERROR, "Error occurred");
    log_event(EVENT_DEBUG, "Debug message");
    log_event(EVENT_INFO, "Ending program");
    return 0;
}