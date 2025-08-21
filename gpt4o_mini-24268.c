//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/inotify.h>
#include <unistd.h>
#include <errno.h>

#define EVENT_SIZE (sizeof(struct inotify_event))
#define BUF_LEN (1024 * (EVENT_SIZE + 16))

void log_event(const char *filename, const char *event) {
    FILE *logfile = fopen("intrusion_log.txt", "a");
    if (logfile == NULL) {
        perror("Failed to open log file");
        return;
    }
    fprintf(logfile, "Alert! File: %s | Event: %s\n", filename, event);
    fclose(logfile);
}

void handle_events(int fd) {
    char buffer[BUF_LEN];
    int length = read(fd, buffer, BUF_LEN);
    
    if (length < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    int i = 0;
    while (i < length) {
        struct inotify_event *event = (struct inotify_event *)&buffer[i];

        if (event->len) {
            if (event->mask & IN_MODIFY) {
                log_event(event->name, "modified");
            }
            if (event->mask & IN_CREATE) {
                log_event(event->name, "created");
            }
            if (event->mask & IN_DELETE) {
                log_event(event->name, "deleted");
            }
            if (event->mask & IN_MOVE) {
                log_event(event->name, "moved");
            }
        }
        i += EVENT_SIZE + event->len;
    }
}

int setup_inotify(const char *path) {
    int fd = inotify_init();
    if (fd < 0) {
        perror("inotify_init");
        exit(EXIT_FAILURE);
    }

    int wd = inotify_add_watch(fd, path, IN_MODIFY | IN_CREATE | IN_DELETE | IN_MOVE);
    if (wd == -1) {
        perror("inotify_add_watch");
        exit(EXIT_FAILURE);
    }

    return fd;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory_to_watch>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *directory_to_watch = argv[1];
    int inotify_fd = setup_inotify(directory_to_watch);
    printf("Monitoring changes in: %s\n", directory_to_watch);

    while (1) {
        handle_events(inotify_fd);
    }

    close(inotify_fd);
    return 0;
}