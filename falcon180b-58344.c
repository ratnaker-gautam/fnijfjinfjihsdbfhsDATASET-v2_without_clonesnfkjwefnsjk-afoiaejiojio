//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 100
#define MAX_LOG_LENGTH 1000000

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int numEvents;
} Log;

void initLog(Log *log) {
    log->numEvents = 0;
}

void addEvent(Log *log, char *event) {
    if (log->numEvents >= MAX_EVENTS) {
        printf("Log is full, cannot add event.\n");
        return;
    }

    strcpy(log->events[log->numEvents].event, event);
    log->events[log->numEvents].timestamp = time(NULL);
    log->numEvents++;
}

void printEvent(Event event) {
    printf("%s - %s\n", ctime(&event.timestamp), event.event);
}

void printLog(Log log) {
    printf("Event Log:\n");

    for (int i = 0; i < log.numEvents; i++) {
        printEvent(log.events[i]);
    }
}

int main() {
    Log log;
    initLog(&log);

    addEvent(&log, "Romeo meets Juliet");
    addEvent(&log, "Romeo and Juliet fall in love");
    addEvent(&log, "Romeo proposes to Juliet");
    addEvent(&log, "Tybalt kills Mercutio");
    addEvent(&log, "Romeo kills Tybalt and is banished");
    addEvent(&log, "Friar Lawrence devises a plan for Romeo and Juliet to be together");
    addEvent(&log, "Romeo and Juliet get married in secret");
    addEvent(&log, "Paris asks Capulet for Juliet's hand in marriage");
    addEvent(&log, "Friar Lawrence gives Juliet a potion to make her appear dead");
    addEvent(&log, "Romeo thinks Juliet is dead and kills himself");
    addEvent(&log, "Juliet wakes up and sees Romeo dead, then kills herself");

    printLog(log);

    return 0;
}