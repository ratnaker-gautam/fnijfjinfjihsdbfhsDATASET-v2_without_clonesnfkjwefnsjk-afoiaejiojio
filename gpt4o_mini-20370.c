//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/inotify.h>
#include <linux/limits.h>

#define EVENT_SIZE ( sizeof (struct inotify_event) )
#define EVENT_BUF_LEN ( 1024 * ( EVENT_SIZE + 16 ) )
#define LOG_FILE "event_log.txt"

void log_event(const char *event_type, const char *filename) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Could not open log file");
        return;
    }

    time_t now = time(NULL);
    char *time_str = ctime(&now);
    // Remove the newline character from the end of time_str
    time_str[strlen(time_str) - 1] = '\0';

    fprintf(log_file, "[%s] Event: %s | File: %s\n", time_str, event_type, filename);
    fclose(log_file);
}

void monitor_directory(const char *directory) {
    int fd = inotify_init();
    if (fd < 0) {
        perror("inotify_init failed");
        exit(EXIT_FAILURE);
    }

    int wd = inotify_add_watch(fd, directory, IN_CREATE | IN_DELETE | IN_MODIFY);
    if (wd == -1) {
        perror("inotify_add_watch failed");
        exit(EXIT_FAILURE);
    }

    char buffer[EVENT_BUF_LEN];
    
    while (1) {
        int length = read(fd, buffer, EVENT_BUF_LEN);
        if (length < 0) {
            perror("read failed");
            break;
        }

        int i = 0;
        while (i < length) {
            struct inotify_event *event = (struct inotify_event *) &buffer[i];
            if (event->len) {
                if (event->mask & IN_CREATE) {
                    log_event("File Created", event->name);
                } else if (event->mask & IN_DELETE) {
                    log_event("File Deleted", event->name);
                } else if (event->mask & IN_MODIFY) {
                    log_event("File Modified", event->name);
                }
            }
            i += EVENT_SIZE + event->len;
        }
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

    // Ensure the directory exists
    if (access(directory_to_monitor, F_OK) == -1) {
        fprintf(stderr, "Directory does not exist: %s\n", directory_to_monitor);
        exit(EXIT_FAILURE);
    }

    // Start monitoring the specified directory
    printf("Monitoring directory: %s\n", directory_to_monitor);
    monitor_directory(directory_to_monitor);

    return 0;
}