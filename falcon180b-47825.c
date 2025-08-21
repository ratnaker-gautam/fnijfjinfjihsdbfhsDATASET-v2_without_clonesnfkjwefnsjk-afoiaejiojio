//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>

#define LOG_FILE "event.log"
#define MAX_LINE_LENGTH 1024
#define MAX_LINE_COUNT 1000

struct event {
    char timestamp[32];
    char message[MAX_LINE_LENGTH];
};

int main() {
    FILE *log_file = NULL;
    char log_path[32];
    sprintf(log_path, "./%s", LOG_FILE);
    int fd = open(log_path, O_CREAT | O_RDWR | O_APPEND, 0644);
    if (fd == -1) {
        printf("Error creating log file!\n");
        exit(1);
    }
    log_file = fdopen(fd, "a");
    if (log_file == NULL) {
        printf("Error opening log file!\n");
        exit(1);
    }

    struct event event_buffer[MAX_LINE_COUNT];
    int event_count = 0;

    while (1) {
        printf("Enter event message: ");
        fgets(event_buffer[event_count].message, MAX_LINE_LENGTH, stdin);
        event_buffer[event_count].message[strcspn(event_buffer[event_count].message, "\n")] = '\0';
        event_count++;

        if (event_count >= MAX_LINE_COUNT) {
            event_count = 0;
        }

        time_t now = time(NULL);
        strftime(event_buffer[event_count].timestamp, 32, "%Y-%m-%d %H:%M:%S", localtime(&now));
        fprintf(log_file, "%s %s\n", event_buffer[event_count].timestamp, event_buffer[event_count].message);

        fflush(log_file);
    }

    fclose(log_file);
    return 0;
}