//Falcon-180B DATASET v1.0 Category: System event logger ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_EVENT_NUM 1000
#define EVENT_LOG_FILE "event_log.txt"
#define EVENT_LOG_MODE 0644

typedef struct {
    char event_name[64];
    time_t event_time;
} event_t;

int event_num = 0;
event_t events[MAX_EVENT_NUM];

void log_event(const char* event_name) {
    if (event_num >= MAX_EVENT_NUM) {
        printf("Event log is full.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm* tm_now = localtime(&now);
    strftime(events[event_num].event_name, sizeof(events[event_num].event_name), "%Y-%m-%d %H:%M:%S", tm_now);
    events[event_num].event_time = now;
    event_num++;
}

void print_event_log() {
    printf("Event log:\n");
    printf("--------------------\n");
    printf("Event Name         Time\n");
    printf("--------------------\n");

    for (int i = 0; i < event_num; i++) {
        printf("%-32s %s\n", events[i].event_name, ctime(&events[i].event_time));
    }
}

void save_event_log() {
    int fd = open(EVENT_LOG_FILE, O_CREAT | O_WRONLY | O_TRUNC, EVENT_LOG_MODE);
    if (fd == -1) {
        printf("Failed to save event log.\n");
        return;
    }

    for (int i = 0; i < event_num; i++) {
        write(fd, events[i].event_name, sizeof(events[i].event_name));
        write(fd, "\n", 1);
    }

    close(fd);
}

int main() {
    log_event("Program started");

    int choice;
    while (1) {
        printf("1. Log event\n");
        printf("2. Print event log\n");
        printf("3. Save event log\n");
        printf("4. Exit\n");
        printf("> ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char event_name[64];
                printf("Enter event name: ");
                scanf("%s", event_name);
                log_event(event_name);
                break;
            case 2:
                print_event_log();
                break;
            case 3:
                save_event_log();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}