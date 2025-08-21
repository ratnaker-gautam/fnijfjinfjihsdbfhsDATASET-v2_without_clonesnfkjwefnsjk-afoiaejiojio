//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/inotify.h>
#include <signal.h>

#define EVENT_SIZE  (sizeof(struct inotify_event))
#define BUF_LEN     (1024 * (EVENT_SIZE + 16))
#define LOG_FILE    "system_events.log"

int keep_running = 1;

void intHandler(int dummy) {
    keep_running = 0;
}

void log_event(const char *event_description) {
    FILE *fp = fopen(LOG_FILE, "a");
    if (fp == NULL) {
        perror("Error opening log file");
        return;
    }
    time_t now = time(NULL);
    fprintf(fp, "[%s] %s\n", ctime(&now), event_description);
    fclose(fp);
}

void setup_inotify(const char *watch_path) {
    int fd = inotify_init();
    if (fd < 0) {
        perror("inotify_init");
        exit(EXIT_FAILURE);
    }

    int wd = inotify_add_watch(fd, watch_path, IN_MODIFY | IN_CREATE | IN_DELETE);
    if (wd < 0) {
        perror("inotify_add_watch");
        exit(EXIT_FAILURE);
    }

    char buffer[BUF_LEN];
    while (keep_running) {
        int length = read(fd, buffer, BUF_LEN);
        if (length < 0) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        for (int i = 0; i < length;) {
            struct inotify_event *event = (struct inotify_event *)&buffer[i];
            char description[256];

            if (event->mask & IN_MODIFY)
                snprintf(description, sizeof(description), "Modified: %s", event->name);
            if (event->mask & IN_CREATE)
                snprintf(description, sizeof(description), "Created: %s", event->name);
            if (event->mask & IN_DELETE)
                snprintf(description, sizeof(description), "Deleted: %s", event->name);

            log_event(description);
            i += EVENT_SIZE + event->len;
        }
    }

    inotify_rm_watch(fd, wd);
    close(fd);
}

void display_commands() {
    printf("Commands:\n");
    printf("1. Start Logging (Press enter to start logging events from a directory)\n");
    printf("2. Stop Logging (Press Ctrl+C)\n");
}

int main() {
    signal(SIGINT, intHandler);
    display_commands();

    char watch_path[256];
    printf("Enter the directory to watch: ");
    fgets(watch_path, sizeof(watch_path), stdin);
    watch_path[strcspn(watch_path, "\n")] = 0; // Remove trailing newline

    if (strlen(watch_path) == 0) {
        fprintf(stderr, "No directory specified, exiting!\n");
        return EXIT_FAILURE;
    }

    setup_inotify(watch_path);

    printf("Logging events from %s...\n", watch_path);
    printf("Press Ctrl+C to stop logging...\n");

    return EXIT_SUCCESS;
}