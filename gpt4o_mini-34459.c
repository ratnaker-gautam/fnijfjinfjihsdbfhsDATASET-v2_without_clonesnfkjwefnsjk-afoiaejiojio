//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/inotify.h>
#include <limits.h>
#include <fcntl.h>

#define EVENT_SIZE (sizeof(struct inotify_event))
#define BUF_LEN (1024 * (EVENT_SIZE + 16))
#define MONITOR_DIR "/tmp"
#define LOG_FILE "intrusion_log.txt"

void *monitor_directory(void *arg) {
    int fd, wd;
    char buffer[BUF_LEN];

    // Initialize inotify
    fd = inotify_init();
    if (fd < 0) {
        perror("inotify_init");
        exit(EXIT_FAILURE);
    }

    // Watch the monitor directory for changes
    wd = inotify_add_watch(fd, MONITOR_DIR, IN_MODIFY | IN_CREATE | IN_DELETE);
    if (wd == -1) {
        perror("inotify_add_watch");
        exit(EXIT_FAILURE);
    }

    // Open log file
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Opening log file failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        int length = read(fd, buffer, BUF_LEN);
        if (length < 0) {
            perror("read");
            close(fd);
            fclose(log_file);
            exit(EXIT_FAILURE);
        }

        int i = 0;
        while (i < length) {
            struct inotify_event *event = (struct inotify_event *)&buffer[i];
            if (event->len) {
                if (event->mask & IN_CREATE) {
                    fprintf(log_file, "File created: %s\n", event->name);
                } else if (event->mask & IN_DELETE) {
                    fprintf(log_file, "File deleted: %s\n", event->name);
                } else if (event->mask & IN_MODIFY) {
                    fprintf(log_file, "File modified: %s\n", event->name);
                }
                fflush(log_file); // Ensure log data is written out immediately
            }
            i += EVENT_SIZE + event->len;
        }
        usleep(100); // Sleep for a while to prevent excessive CPU usage
    }

    // Clean up
    inotify_rm_watch(fd, wd);
    close(fd);
    fclose(log_file);
    return NULL;
}

int main() {
    pthread_t monitor_thread;

    // Creating a thread to monitor the directory
    if (pthread_create(&monitor_thread, NULL, monitor_directory, NULL) != 0) {
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }

    printf("Monitoring directory: %s for changes. Logging to: %s\n", MONITOR_DIR, LOG_FILE);

    // Join the thread to wait for its completion (this will be infinite)
    pthread_join(monitor_thread, NULL);

    return 0;
}