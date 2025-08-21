//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: mathematical
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define BUFFER_SIZE 256

typedef struct {
    double time;        // Log timestamp
    double value;      // Log value
    char description[BUFFER_SIZE]; // Description of the log entry
} LogEntry;

typedef struct {
    LogEntry entries[MAX_LOG_ENTRIES];
    int size;          // Current number of log entries
} Log;

void initializeLog(Log *log) {
    log->size = 0;
}

int addLogEntry(Log *log, double time, double value, const char *description) {
    if (log->size >= MAX_LOG_ENTRIES) {
        printf("Log is full. Cannot add new entry.\n");
        return -1;
    }
    log->entries[log->size].time = time;
    log->entries[log->size].value = value;
    strncpy(log->entries[log->size].description, description, BUFFER_SIZE);
    log->size++;
    return 0;
}

void printLog(const Log *log) {
    printf("Log Entries:\n");
    printf("Index\tTime\tValue\tDescription\n");
    for (int i = 0; i < log->size; i++) {
        printf("%d\t%.2lf\t%.2lf\t%s\n", i, log->entries[i].time, log->entries[i].value, log->entries[i].description);
    }
}

double calculateAverage(const Log *log) {
    double sum = 0;
    for (int i = 0; i < log->size; i++) {
        sum += log->entries[i].value;
    }
    return log->size > 0 ? sum / log->size : 0;
}

double calculateStandardDeviation(const Log *log) {
    double avg = calculateAverage(log);
    double sum = 0;
    for (int i = 0; i < log->size; i++) {
        sum += pow(log->entries[i].value - avg, 2);
    }
    return log->size > 1 ? sqrt(sum / (log->size - 1)) : 0;
}

void findMaxMin(const Log *log, double *max, double *min) {
    if (log->size == 0) {
        *max = INFINITY;
        *min = -INFINITY;
        return;
    }
    *max = log->entries[0].value;
    *min = log->entries[0].value;
    for (int i = 1; i < log->size; i++) {
        if (log->entries[i].value > *max) {
            *max = log->entries[i].value;
        }
        if (log->entries[i].value < *min) {
            *min = log->entries[i].value;
        }
    }
}

void analyzeLog(const Log *log) {
    if (log->size == 0) {
        printf("No log entries to analyze.\n");
        return;
    }
    double avg = calculateAverage(log);
    double stddev = calculateStandardDeviation(log);
    double max, min;
    findMaxMin(log, &max, &min);
    
    printf("Log Analysis:\n");
    printf("Average Value: %.2lf\n", avg);
    printf("Standard Deviation: %.2lf\n", stddev);
    printf("Max Value: %.2lf\n", max);
    printf("Min Value: %.2lf\n", min);
}

int main() {
    Log log;
    initializeLog(&log);
    
    // Sample log entries generation
    for (int i = 0; i < 10; i++) {
        double time = i * 1.5;
        double value = sin(time) + (double)(rand() % 10); // Adding randomness to the sine function
        char description[BUFFER_SIZE];
        snprintf(description, BUFFER_SIZE, "Entry %d", i);
        addLogEntry(&log, time, value, description);
    }
    
    printLog(&log);
    analyzeLog(&log);
    
    return 0;
}