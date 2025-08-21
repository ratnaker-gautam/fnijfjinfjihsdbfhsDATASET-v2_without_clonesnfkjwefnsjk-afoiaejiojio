//Falcon-180B DATASET v1.0 Category: System event logger ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LOG_FILE "event.log"
#define MAX_LINE_LENGTH 1024

typedef enum {
    DEBUG = 0,
    INFO = 1,
    WARN = 2,
    ERROR = 3,
    CRITICAL = 4
} LogLevel;

void log_event(LogLevel level, const char* message) {
    FILE* log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm* time_info = localtime(&now);
    char time_buffer[32];
    strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", time_info);

    char level_buffer[16];
    switch (level) {
        case DEBUG:
            strcpy(level_buffer, "DEBUG");
            break;
        case INFO:
            strcpy(level_buffer, "INFO");
            break;
        case WARN:
            strcpy(level_buffer, "WARN");
            break;
        case ERROR:
            strcpy(level_buffer, "ERROR");
            break;
        case CRITICAL:
            strcpy(level_buffer, "CRITICAL");
            break;
    }

    char message_buffer[MAX_LINE_LENGTH];
    snprintf(message_buffer, MAX_LINE_LENGTH, "[%s] [%s] %s\n", level_buffer, time_buffer, message);

    fwrite(message_buffer, strlen(message_buffer), 1, log_file);
    fclose(log_file);
}

int main() {
    log_event(DEBUG, "Starting program...");

    int result = system("ls -l");
    if (result!= 0) {
        log_event(ERROR, "Failed to execute system command.");
    } else {
        log_event(INFO, "System command executed successfully.");
    }

    log_event(DEBUG, "Exiting program...");

    return 0;
}