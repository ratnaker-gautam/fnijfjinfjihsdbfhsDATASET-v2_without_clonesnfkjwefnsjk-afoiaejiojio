//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/inotify.h>
#include <pthread.h>
#include <stdbool.h>

#define EVENT_SIZE  (sizeof(struct inotify_event))
#define BUF_LEN     (1024 * (EVENT_SIZE + 16))
#define MAX_PATH_LENGTH 256

// Structure to hold a detected intrusion event
typedef struct {
    char filePath[MAX_PATH_LENGTH];
    char action[30];
} IntrusionEvent;

// Function to log intrusion events to a log file
void logEvent(IntrusionEvent event) {
    FILE *logFile = fopen("intrusion_log.txt", "a");
    if (logFile == NULL) {
        perror("Failed to open log file");
        return;
    }
    fprintf(logFile, "File: %s | Action: %s\n", event.filePath, event.action);
    fclose(logFile);
}

// Thread function to monitor file system changes
void* monitorFileSystem(void* arg) {
    int fd, wd;
    char buffer[BUF_LEN];

    // Set up inotify to monitor a specific directory
    fd = inotify_init();
    if (fd < 0) {
        perror("inotify_init");
        return NULL;
    }

    // Watch for modifications and deletions
    wd = inotify_add_watch(fd, (char*)arg, IN_MODIFY | IN_DELETE);
    if (wd == -1) {
        perror("inotify_add_watch");
        close(fd);
        return NULL;
    }

    while (true) {
        int length = read(fd, buffer, BUF_LEN);
        if (length < 0) {
            perror("read");
            break;
        }

        int i = 0;
        while (i < length) {
            struct inotify_event *event = (struct inotify_event*)&buffer[i];

            // Prepare an intrusion event structure
            IntrusionEvent intrusionEvent;
            strncpy(intrusionEvent.filePath, event->name, MAX_PATH_LENGTH);

            if (event->mask & IN_MODIFY) {
                strcpy(intrusionEvent.action, "Modified");
                logEvent(intrusionEvent);
            }

            if (event->mask & IN_DELETE) {
                strcpy(intrusionEvent.action, "Deleted");
                logEvent(intrusionEvent);
            }

            i += EVENT_SIZE + event->len;
        }
    }

    // Clean up
    inotify_rm_watch(fd, wd);
    close(fd);
    return NULL;
}

// Function to display instructions
void displayInstructions() {
    printf("Intrusion Detection System\n");
    printf("Monitoring changes in the specified directory...\n");
    printf("Press Ctrl+C to stop.\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <directory_to_monitor>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Display instructions
    displayInstructions();

    // Create a monitoring thread
    pthread_t monitorThread;
    if (pthread_create(&monitorThread, NULL, monitorFileSystem, argv[1]) != 0) {
        perror("Failed to create monitoring thread");
        return EXIT_FAILURE;
    }

    // Wait for the monitoring thread to finish
    pthread_join(monitorThread, NULL);
    return EXIT_SUCCESS;
}