//LLAMA2-13B DATASET v1.0 Category: System event logger ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_MESSAGE_LENGTH 255

struct event {
    char date[20];
    char time[20];
    char message[MAX_MESSAGE_LENGTH];
};

struct log {
    struct event events[MAX_EVENTS];
    int head, tail;
};

void add_event(struct log *log, char *date, char *time, char *message) {
    if (log->tail == MAX_EVENTS) {
        printf("O cursed log, thou art full! Choose ye which events to discard...\n");
        return;
    }

    strcpy(log->events[log->tail].date, date);
    strcpy(log->events[log->tail].time, time);
    strcpy(log->events[log->tail].message, message);
    log->tail++;
}

void print_log(struct log *log) {
    printf("The log of events, written in the yeer of our Lord %d:\n", get_year());
    for (int i = log->head; i < log->tail; i++) {
        printf("On %s, at %s, there happened: %s\n",
               log->events[i].date, log->events[i].time, log->events[i].message);
    }
}

int get_year() {
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    return tm->tm_year + 1900;
}

int main() {
    struct log log;

    log.head = 0;
    log.tail = 0;

    add_event(&log, "Yesterdae", "Euen", "Went to ye tavern and dranke much ale");
    add_event(&log, "To daye", "Nine", "Went to ye market and boughte a new cloake");
    add_event(&log, "To morowe", "Six", "Went to ye castle and met with ye kinge");

    print_log(&log);

    return 0;
}