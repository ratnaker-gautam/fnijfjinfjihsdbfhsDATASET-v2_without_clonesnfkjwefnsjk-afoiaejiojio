//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/inotify.h>
#include <time.h>

#define EVENT_SIZE  ( sizeof (struct inotify_event) )
#define EVENT_BUF_LEN     (1024 * ( EVENT_SIZE + 16 ))

void log_event(const char *event) {
    time_t now;
    time(&now);
    FILE *logfile = fopen("intrusion_log.txt", "a");
    if (logfile == NULL) {
        fprintf(stderr, "Could not open log file for writing\n");
        return;
    }
    fprintf(logfile, "[%s] %s\n", ctime(&now), event);
    fclose(logfile);
}

void monitor_directory(const char *path) {
    int length, i = 0;
    int fd = inotify_init();
    if (fd < 0) {
        perror("inotify_init");
    }

    int wd = inotify_add_watch(fd, path, IN_MODIFY | IN_CREATE | IN_DELETE | IN_ACCESS);
    if (wd == -1) {
        fprintf(stderr, "Cannot watch '%s'\n", path);
        perror("inotify_add_watch");
        exit(EXIT_FAILURE);
    }

    char buffer[EVENT_BUF_LEN];

    while (1) {
        length = read(fd, buffer, EVENT_BUF_LEN);
        if (length < 0) {
            perror("read");
        }

        while (i < length) {
            struct inotify_event *event = (struct inotify_event *) &buffer[i];
            if (event->len) {
                if (event->mask & IN_CREATE) {
                    char log_message[256];
                    snprintf(log_message, sizeof(log_message), "File %s created.", event->name);
                    log_event(log_message);
                }
                if (event->mask & IN_DELETE) {
                    char log_message[256];
                    snprintf(log_message, sizeof(log_message), "File %s deleted.", event->name);
                    log_event(log_message);
                }
                if (event->mask & IN_MODIFY) {
                    char log_message[256];
                    snprintf(log_message, sizeof(log_message), "File %s modified.", event->name);
                    log_event(log_message);
                }
                if (event->mask & IN_ACCESS) {
                    char log_message[256];
                    snprintf(log_message, sizeof(log_message), "File %s accessed.", event->name);
                    log_event(log_message);
                }
            }
            i += EVENT_SIZE + event->len;
        }
        i = 0;
    }

    inotify_rm_watch(fd, wd);
    close(fd);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <directory_to_monitor>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    printf("Monitoring directory: %s\n", argv[1]);
    monitor_directory(argv[1]);

    return 0;
}