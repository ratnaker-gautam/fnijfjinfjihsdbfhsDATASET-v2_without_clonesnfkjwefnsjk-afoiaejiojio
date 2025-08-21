//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

/* A whimsical yet effective approach to recording system events. */

#define LOG_FILE "system_event_log.txt"
#define MAX_EVENT_LENGTH 256

/* Function to get the current time as a string */
const char *current_time_string() {
    static char buffer[20];
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_info);
    return buffer;
}

/* Function to log an event */
void log_event(const char *event) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }
    fprintf(file, "[%s] %s\n", current_time_string(), event);
    fclose(file);
}

/* Function to simulate a process that generates events */
void simulate_events() {
    const char *events[] = {
        "User logged in",
        "File created: report.txt",
        "File deleted: old_data.txt",
        "User logged out",
        "System shutdown initiated",
        "Backup completed",
        "File modified: config.cfg",
        "User changed password"
    };
    
    size_t num_events = sizeof(events) / sizeof(events[0]);

    /* A loop which generates random events to log */
    while (1) {
        int random_index = rand() % num_events;
        log_event(events[random_index]);

        /* Sleep for a while to simulate time between events */
        sleep(2);
    }
}

int main() {
    /* Setting a seed for randomness */
    srand((unsigned int)time(NULL));
    
    /* Creating or clearing the log file */
    int fd = open(LOG_FILE, O_CREAT | O_TRUNC | O_WRONLY, 0644);
    if (fd == -1) {
        perror("Could not create log file");
        return EXIT_FAILURE;
    }
    close(fd);

    /* Initiating the delightful logging of events */
    printf("Starting the system event logger...\n");
    simulate_events();

    return EXIT_SUCCESS; /* The end of our delightful tale */
}