//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_SIZE 1024
#define LOG_FILE "event_log.txt"

typedef enum {
    EVENT_INFO,
    EVENT_WARNING,
    EVENT_ERROR
} EventType;

const char* eventTypeToString(EventType type) {
    switch (type) {
        case EVENT_INFO: return "INFO";
        case EVENT_WARNING: return "WARNING";
        case EVENT_ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

void logEvent(EventType type, const char *message) {
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        perror("Unable to open log file");
        return;
    }

    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    char timeBuffer[26];
    strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M:%S", tm_info);

    fprintf(file, "[%s] [%s] %s\n", timeBuffer, eventTypeToString(type), message);
    fclose(file);
}

void romanticEventLog() {
    logEvent(EVENT_INFO, "The stars aligned for a fateful meeting.");
    logEvent(EVENT_WARNING, "Clouds began to gather, a storm loomed ahead.");
    logEvent(EVENT_INFO, "A gentle breeze whispered ancient secrets of love.");
    logEvent(EVENT_ERROR, "A heart shattered, leaving echoes of sorrow.");
}

void logLoveLetter(char *loverName) {
    char message[MAX_LOG_SIZE];
    snprintf(message, MAX_LOG_SIZE, "Dear %s, my heart races as I pen these words...", loverName);
    logEvent(EVENT_INFO, message);
}

void logPromises() {
    logEvent(EVENT_INFO, "A promise made under the veil of the starlit sky.");
    logEvent(EVENT_WARNING, "A warning of the tempests that may come.");
    logEvent(EVENT_INFO, "Yet, our love is a sturdy ship, weathering the storms.");
}

void logAspirations(char *dreams) {
    char message[MAX_LOG_SIZE];
    snprintf(message, MAX_LOG_SIZE, "Together, we have dreams like constellations: %s", dreams);
    logEvent(EVENT_INFO, message);
}

void logParting() {
    logEvent(EVENT_INFO, "With heavy hearts, we took separate paths.");
    logEvent(EVENT_WARNING, "Distance, the cruel mistress, began her work.");
    logEvent(EVENT_ERROR, "Tears fell like rain on the pavement of our memories.");
}

void logReunion() {
    logEvent(EVENT_INFO, "The universe conspired, bringing us together once more.");
    logEvent(EVENT_INFO, "My heart raced, as I saw you across the crowded room.");
    logEvent(EVENT_INFO, "Our eyes met, rekindling flames long thought extinguished.");
}

void readLog() {
    printf("Reading event log:\n");
    FILE *file = fopen(LOG_FILE, "r");
    if (!file) {
        perror("Unable to open log file");
        return;
    }
    
    char line[MAX_LOG_SIZE];
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);
}

int main() {
    // Clearing the log file at the beginning of the program
    FILE *file = fopen(LOG_FILE, "w");
    if (file) fclose(file);

    romanticEventLog();
    logLoveLetter("Beloved");
    logPromises();
    logAspirations("to roam the world, hand in hand");
    logParting();
    logReunion();

    readLog(); // Display the log after performing the events

    return 0;
}