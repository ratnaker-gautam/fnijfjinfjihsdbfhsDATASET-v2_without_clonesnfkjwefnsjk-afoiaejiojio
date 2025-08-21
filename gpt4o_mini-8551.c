//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/inotify.h>

#define EVENT_SIZE  (sizeof(struct inotify_event))
#define MAX_EVENTS  1024
#define NAME_LEN    16
#define LOG_FILE    "system_event.log"

void log_event(const char *event_description) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (!log_file) {
        perror("Failed to open log file");
        return;
    }
    time_t now = time(NULL);
    fprintf(log_file, "[%s] %s\n", ctime(&now), event_description);
    fclose(log_file);
}

void handle_events(int fd) {
    char buffer[MAX_EVENTS * (EVENT_SIZE + NAME_LEN)];
    int length = read(fd, buffer, sizeof(buffer));
    
    int i = 0;
    while (i < length) {
        struct inotify_event *event = (struct inotify_event *)&buffer[i];

        if (event->mask & IN_CREATE) {
            char event_description[100];
            snprintf(event_description, sizeof(event_description), "File created: %s", event->name);
            log_event(event_description);
        }
        if (event->mask & IN_DELETE) {
            char event_description[100];
            snprintf(event_description, sizeof(event_description), "File deleted: %s", event->name);
            log_event(event_description);
        }
        if (event->mask & IN_MODIFY) {
            char event_description[100];
            snprintf(event_description, sizeof(event_description), "File modified: %s", event->name);
            log_event(event_description);
        }
        
        i += EVENT_SIZE + event->len;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <directory_to_watch>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *watch_directory = argv[1];
    
    int inotify_fd = inotify_init();
    if (inotify_fd < 0) {
        perror("inotify_init");
        return EXIT_FAILURE;
    }

    int watch_descriptor = inotify_add_watch(inotify_fd, watch_directory,
                                             IN_CREATE | IN_DELETE | IN_MODIFY);
    if (watch_descriptor < 0) {
        perror("inotify_add_watch");
        close(inotify_fd);
        return EXIT_FAILURE;
    }

    printf("Watching directory: %s\n", watch_directory);
    log_event("Started watching directory");

    while (1) {
        handle_events(inotify_fd);
    }
    
    inotify_rm_watch(inotify_fd, watch_descriptor);
    close(inotify_fd);

    return EXIT_SUCCESS;
}