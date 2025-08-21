//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/inotify.h>
#include <limits.h>
#include <string.h>
#include <signal.h>

#define EVENT_SIZE  ( sizeof (struct inotify_event) )
#define BUF_LEN     ( 1024 * ( EVENT_SIZE + 16 ) )

volatile sig_atomic_t keepRunning = 1;

void handle_sigint(int sig) {
    keepRunning = 0;
}

void process_event(struct inotify_event *event) {
    if (event->len) {
        if (event->mask & IN_CREATE) {
            printf("File created: %s\n", event->name);
        }
        else if (event->mask & IN_DELETE) {
            printf("File deleted: %s\n", event->name);
        }
        else if (event->mask & IN_MODIFY) {
            printf("File modified: %s\n", event->name);
        }
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory_to_monitor>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Set up signal handler for graceful exit
    signal(SIGINT, handle_sigint);

    int fd;
    int wd;
    char buffer[BUF_LEN];

    // Initialize inotify
    fd = inotify_init();
    if (fd < 0) {
        perror("inotify_init");
        return EXIT_FAILURE;
    }

    // Add watch for the specified directory
    wd = inotify_add_watch(fd, argv[1], IN_CREATE | IN_DELETE | IN_MODIFY);
    if (wd == -1) {
        perror("inotify_add_watch");
        close(fd);
        return EXIT_FAILURE;
    }

    printf("Monitoring the directory: %s\n", argv[1]);
    printf("Press Ctrl+C to exit.\n");

    // Asynchronously wait for events
    while (keepRunning) {
        int length = read(fd, buffer, BUF_LEN);
        if (length < 0) {
            perror("read");
            break;
        }
        
        // Process all events in the buffer
        for (int i = 0; i < length; ) {
            struct inotify_event *event = (struct inotify_event *)&buffer[i];
            process_event(event);
            i += EVENT_SIZE + event->len;
        }
    }

    // Clean up
    inotify_rm_watch(fd, wd);
    close(fd);
    printf("Exiting...\n");
    return EXIT_SUCCESS;
}