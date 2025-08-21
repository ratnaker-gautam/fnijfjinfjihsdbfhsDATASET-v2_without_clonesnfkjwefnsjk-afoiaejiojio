//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define LOG_PATH "application.log"

void timestamp(char *buffer) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
}

void log_message(const char *level, const char *message) {
    FILE *file = fopen(LOG_PATH, "a");
    if (file != NULL) {
        char time_buffer[26];
        timestamp(time_buffer);
        fprintf(file, "[%s] [%s] %s\n", time_buffer, level, message);
        fclose(file);
    }
}

void read_logs() {
    char line[MAX_LOG_SIZE];
    FILE *file = fopen(LOG_PATH, "r");
    if (file == NULL) {
        perror("Could not open log file");
        return;
    }
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);
}

void simulate_application() {
    const char *messages[] = {
        "Application started successfully.",
        "Check for configuration file.",
        "Configuration file loaded.",
        "Connecting to the database.",
        "Database connection established.",
        "Performing some operations.",
        "An error occurred: Unable to fetch data.",
        "Attempting to reconnect to the database.",
        "Database reconnection successful.",
        "Application terminated."
    };
    const char *levels[] = {
        "INFO",
        "INFO",
        "INFO",
        "INFO",
        "INFO",
        "INFO",
        "ERROR",
        "WARNING",
        "INFO",
        "INFO"
    };

    int message_count = sizeof(messages) / sizeof(messages[0]);
    for (int i = 0; i < message_count; i++) {
        log_message(levels[i], messages[i]);
        sleep(1); // pause for a second to simulate time passing
    }
}

int main() {
    log_message("INFO", "Log analysis started.");
    simulate_application();
    log_message("INFO", "Log analysis completed.");

    printf("Logs from the application:\n");
    read_logs();

    return 0;
}