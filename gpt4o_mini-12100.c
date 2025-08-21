//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/inotify.h>
#include <fcntl.h>

#define EVENT_SIZE  ( sizeof (struct inotify_event) )
#define EVENT_BUFFER_LEN ( 1024 * ( EVENT_SIZE + 16 ) )
#define LOG_FILE "intrusion_log.txt"
#define MONITOR_DIR "/path/to/monitor"

void log_event(const char *event_desc) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }
    
    time_t now;
    time(&now);
    fprintf(log_file, "[%s] %s\n", ctime(&now), event_desc);
    fclose(log_file);
}

void monitor_directory(const char *directory) {
    int fd, wd, length, i = 0;
    char buffer[EVENT_BUFFER_LEN];

    fd = inotify_init();
    if (fd < 0) {
        perror("inotify_init");
        exit(EXIT_FAILURE);
    }

    wd = inotify_add_watch(fd, directory, IN_MODIFY | IN_CREATE | IN_DELETE);
    
    while (1) {
        length = read(fd, buffer, EVENT_BUFFER_LEN);
        if (length < 0) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        while (i < length) {
            struct inotify_event *event = (struct inotify_event *) &buffer[i];
            if (event->mask & IN_CREATE) {
                char event_desc[256];
                snprintf(event_desc, sizeof(event_desc), "File created: %s", event->name);
                log_event(event_desc);
            }
            if (event->mask & IN_DELETE) {
                char event_desc[256];
                snprintf(event_desc, sizeof(event_desc), "File deleted: %s", event->name);
                log_event(event_desc);
            }
            if (event->mask & IN_MODIFY) {
                char event_desc[256];
                snprintf(event_desc, sizeof(event_desc), "File modified: %s", event->name);
                log_event(event_desc);
            }
            i += EVENT_SIZE + event->len;
        }
        i = 0; // Reset index for next read
    }

    inotify_rm_watch(fd, wd);
    close(fd);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory_to_monitor>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *directory_to_monitor = argv[1];
    
    // Check if the directory exists
    if (access(directory_to_monitor, F_OK) == -1) {
        perror("Directory does not exist");
        exit(EXIT_FAILURE);
    }

    printf("Monitoring changes in directory: %s\n", directory_to_monitor);
    monitor_directory(directory_to_monitor);

    return 0;
}