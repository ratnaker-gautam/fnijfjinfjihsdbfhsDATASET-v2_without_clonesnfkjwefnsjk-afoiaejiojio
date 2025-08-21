//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/inotify.h>
#include <time.h>

#define EVENT_SIZE (sizeof(struct inotify_event))
#define EVENT_BUF_LEN (1024 * (EVENT_SIZE + 16))
#define LOG_FILE "intrusion_log.txt"

// Function to log intrusion events
void log_event(const char *message) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Could not open log file");
        return;
    }
    time_t now = time(NULL);
    fprintf(file, "[%s] %s\n", ctime(&now), message);
    fclose(file);
}

// Function to handle file system events
void handle_event(struct inotify_event *event) {
    char log_message[256];

    if (event->len) {
        if (event->mask & IN_CREATE) {
            snprintf(log_message, sizeof(log_message), "File %s created.", event->name);
            log_event(log_message);
        } else if (event->mask & IN_DELETE) {
            snprintf(log_message, sizeof(log_message), "File %s deleted.", event->name);
            log_event(log_message);
        } else if (event->mask & IN_MODIFY) {
            snprintf(log_message, sizeof(log_message), "File %s modified.", event->name);
            log_event(log_message);
        }
    }
}

// Function to initialize inotify for monitoring a directory
int initialize_inotify(const char *path) {
    int fd;
    fd = inotify_init();
    if (fd < 0) {
        perror("inotify_init");
        exit(EXIT_FAILURE);
    }

    int wd = inotify_add_watch(fd, path, IN_CREATE | IN_DELETE | IN_MODIFY);
    if (wd == -1) {
        perror("inotify_add_watch");
        exit(EXIT_FAILURE);
    }

    return fd;
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <path_to_monitor>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *path_to_monitor = argv[1];
    int fd = initialize_inotify(path_to_monitor);
    
    printf("Monitoring changes in directory: %s\n", path_to_monitor);
    printf("Press Ctrl+C to stop monitoring...\n");

    char buffer[EVENT_BUF_LEN];

    while (1) {
        int length = read(fd, buffer, EVENT_BUF_LEN);
        if (length < 0) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        int i = 0;
        while (i < length) {
            struct inotify_event *event = (struct inotify_event *) &buffer[i];
            handle_event(event);
            i += EVENT_SIZE + event->len;
        }
    }

    // Clean up
    inotify_rm_watch(fd, 0);
    close(fd);
    
    return 0;
}