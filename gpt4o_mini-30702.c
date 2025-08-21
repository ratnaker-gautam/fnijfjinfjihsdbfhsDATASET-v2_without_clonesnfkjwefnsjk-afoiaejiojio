//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/types.h>

// Define the log file name
#define LOG_FILE "event_log.txt"

// Shape definitions for logging
#define SHAPE_CIRCLE "🔴"
#define SHAPE_TRIANGLE "🔺"
#define SHAPE_SQUARE "⬛"
#define SHAPE_STAR "⭐"
#define SHAPE_HEART "❤️"

// Structure to hold the event details
typedef struct {
    time_t time;
    char shape[10];
    char event_type[20];
    char target_file[256];
} Event;

// Function to get the current time as a string
void get_current_time(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", t);
}

// Function to log an event to the log file
void log_event(Event evt) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file) {
        char time_buffer[20];
        get_current_time(time_buffer, sizeof(time_buffer));
        fprintf(file, "%s | %s | %s | %s\n", time_buffer, evt.shape, evt.event_type, evt.target_file);
        fclose(file);
    }
}

// Function to get a random shape for logging
const char* get_random_shape() {
    const char *shapes[] = {SHAPE_CIRCLE, SHAPE_TRIANGLE, SHAPE_SQUARE, SHAPE_STAR, SHAPE_HEART};
    return shapes[rand() % 5];
}

// Function to simulate file monitoring and logging
void monitor_files() {
    const char *files_to_monitor[] = {"test_file.txt", "demo_file.txt"};
    int num_files = sizeof(files_to_monitor) / sizeof(files_to_monitor[0]);

    for (;;) {
        for (int i = 0; i < num_files; i++) {
            struct stat file_stat;
            const char *file_name = files_to_monitor[i];

            // Check if file exists
            if (stat(file_name, &file_stat) == 0) {
                // File exists, log if it has been modified
                static time_t last_mod_time[2] = {0, 0};
                if (last_mod_time[i] != file_stat.st_mtime) {
                    Event evt;
                    last_mod_time[i] = file_stat.st_mtime;
                    strcpy(evt.event_type, "MODIFIED");
                    strcpy(evt.target_file, file_name);
                    strcpy(evt.shape, get_random_shape());
                    log_event(evt);
                }
            } else {
                // File does not exist, log deletion
                Event evt;
                strcpy(evt.event_type, "DELETED");
                strcpy(evt.target_file, file_name);
                strcpy(evt.shape, get_random_shape());
                log_event(evt);
            }
        }
        usleep(1000000); // Sleep for 1 second before checking again
    }
}

// Main function to set up the logger
int main() {
    // Seed random number generator
    srand(time(NULL));

    // Notify starting
    printf("Starting the shape-shifting event logger...\n");

    // Monitor specified files
    monitor_files();

    return 0;
}