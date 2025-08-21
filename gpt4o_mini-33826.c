//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRAVELS 100
#define TIME_PERIODS 10

typedef struct {
    int year;
    int month;
    int day;
} Date;

typedef struct {
    Date date;
    char event[100];
} TimeTravelEvent;

typedef struct {
    TimeTravelEvent events[MAX_TRAVELS];
    int count;
} TimeTravelLog;

void initializeLog(TimeTravelLog *log) {
    log->count = 0;
}

void addEvent(TimeTravelLog *log, int year, int month, int day, const char *event) {
    if (log->count < MAX_TRAVELS) {
        log->events[log->count].date.year = year;
        log->events[log->count].date.month = month;
        log->events[log->count].date.day = day;
        snprintf(log->events[log->count].event, sizeof(log->events[log->count].event), "%s", event);
        log->count++;
    } else {
        printf("Log is full! Can't add more events.\n");
    }
}

void displayLog(const TimeTravelLog *log) {
    printf("\nTime Travel Log:\n");
    printf("---------------------------------------------------\n");
    for (int i = 0; i < log->count; i++) {
        printf("Event on %04d-%02d-%02d: %s\n",
               log->events[i].date.year,
               log->events[i].date.month,
               log->events[i].date.day,
               log->events[i].event);
    }
    printf("---------------------------------------------------\n");
}

int randomYear() {
    return 1900 + rand() % (2023 - 1900); 
}

int randomMonth() {
    return 1 + rand() % 12;
}

int randomDay(int month) {
    int day;
    switch (month) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            day = 1 + rand() % 31;
            break;
        case 4: case 6: case 9: case 11:
            day = 1 + rand() % 30;
            break;
        case 2:
            day = 1 + rand() % 28; // Ignore leap years for simplicity
            break;
        default:
            day = 1; // Default case
    }
    return day;
}

void generateRandomEvents(TimeTravelLog *log) {
    const char *events[TIME_PERIODS] = {
        "Visited the signing of the Declaration of Independence",
        "Witnessed the fall of the Berlin Wall",
        "Saw the first Moon landing",
        "Attended the World Expo 1967",
        "Met Albert Einstein",
        "Danced in the Roaring Twenties",
        "Discovered the fountain of youth",
        "Watched the first human flight",
        "Saw the building of the Great Pyramid",
        "Celebrated Y2K in style"
    };

    for (int i = 0; i < TIME_PERIODS; i++) {
        int year = randomYear();
        int month = randomMonth();
        int day = randomDay(month);
        addEvent(log, year, month, day, events[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    TimeTravelLog log;
    
    initializeLog(&log);
    generateRandomEvents(&log);
    
    displayLog(&log);
    
    return 0;
}