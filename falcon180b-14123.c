//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>
#include <pthread.h>

#define MAX_EVENT_SIZE 4096
#define EVENT_FILE "/var/log/syslog"

typedef struct {
    char event[MAX_EVENT_SIZE];
    int event_size;
} event_t;

void *monitor_syslog(void *arg) {
    FILE *fp;
    event_t event;

    fp = fopen(EVENT_FILE, "r");
    if (fp == NULL) {
        printf("Error opening syslog file.\n");
        exit(1);
    }

    while (1) {
        memset(&event, 0, sizeof(event));
        if (fgets(event.event, MAX_EVENT_SIZE, fp) == NULL) {
            printf("Error reading event from syslog file.\n");
            exit(1);
        }
        event.event_size = strlen(event.event);

        if (strstr(event.event, "authentication failure")!= NULL) {
            printf("Possible intrusion detected: authentication failure\n");
        } else if (strstr(event.event, "root login")!= NULL) {
            printf("Possible intrusion detected: root login\n");
        }
    }

    fclose(fp);
    return NULL;
}

int main() {
    pthread_t thread_id;
    int rc;

    rc = pthread_create(&thread_id, NULL, monitor_syslog, NULL);
    if (rc!= 0) {
        printf("Error creating thread.\n");
        exit(1);
    }

    while (1) {
        sleep(1);
    }

    return 0;
}