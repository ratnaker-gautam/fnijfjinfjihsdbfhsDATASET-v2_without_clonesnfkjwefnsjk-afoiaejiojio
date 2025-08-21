//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/inotify.h>
#include <pthread.h>

#define EVENT_SIZE  ( sizeof (struct inotify_event) )
#define BUF_LEN     ( 1024 * ( EVENT_SIZE + 16 ) )

struct Alert {
    char filepath[256];
    char action[32];
};

void *monitor_directory(void *arg) {
    char *dirname = (char *)arg;
    int fd = inotify_init();
    
    if (fd < 0) {
        perror("inotify_init");
        pthread_exit(NULL);
    }

    int wd = inotify_add_watch(fd, dirname, IN_MODIFY | IN_DELETE | IN_CREATE);
    
    if (wd == -1) {
        perror("inotify_add_watch");
        close(fd);
        pthread_exit(NULL);
    }

    char buffer[BUF_LEN];
    while (1) {
        int length = read(fd, buffer, BUF_LEN);
        if (length < 0) {
            perror("read");
            break;
        }

        int i = 0;
        while (i < length) {
            struct inotify_event *event = (struct inotify_event *)&buffer[i];

            struct Alert alert;
            snprintf(alert.filepath, sizeof(alert.filepath), "%s", event->name);

            if (event->mask & IN_CREATE) {
                snprintf(alert.action, sizeof(alert.action), "created");
                printf("Alert: File %s %s\n", alert.filepath, alert.action);
            }
            if (event->mask & IN_DELETE) {
                snprintf(alert.action, sizeof(alert.action), "deleted");
                printf("Alert: File %s %s\n", alert.filepath, alert.action);
            }
            if (event->mask & IN_MODIFY) {
                snprintf(alert.action, sizeof(alert.action), "modified");
                printf("Alert: File %s %s\n", alert.filepath, alert.action);
            }

            i += EVENT_SIZE + event->len;
        }
    }

    close(wd);
    close(fd);
    pthread_exit(NULL);
}

void *log_alerts(void *arg) {
    struct Alert *alert = (struct Alert *)arg;
    FILE *log_file = fopen("alerts.log", "a");
    if (log_file == NULL) {
        perror("fopen");
        pthread_exit(NULL);
    }

    fprintf(log_file, "File %s %s\n", alert->filepath, alert->action);
    fclose(log_file);
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <directory to monitor>\n", argv[0]);
        return EXIT_FAILURE;
    }

    pthread_t monitor_thread;
    if (pthread_create(&monitor_thread, NULL, monitor_directory, argv[1])) {
        perror("Thread creation failed");
        return EXIT_FAILURE;
    }

    pthread_join(monitor_thread, NULL);
    return EXIT_SUCCESS;
}