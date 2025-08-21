//Code Llama-13B DATASET v1.0 Category: Log analysis ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Structure to store log data
typedef struct {
    char timestamp[30];
    char event[30];
    char level[10];
    char message[100];
} LogEntry;

// Function to parse log data from a file
void parseLogData(FILE* file, LogEntry* logEntries, int* numEntries) {
    // Initialize variables
    int lineCount = 0;
    char line[1024];

    // Read each line of the file
    while (fgets(line, 1024, file) != NULL) {
        // Check if the line contains log data
        if (strstr(line, "LOG_INFO") != NULL) {
            // Parse the log data
            sscanf(line, "%s %s %s %s", logEntries[lineCount].timestamp, logEntries[lineCount].event, logEntries[lineCount].level, logEntries[lineCount].message);
            lineCount++;
        }
    }

    // Set the number of log entries
    *numEntries = lineCount;
}

// Function to calculate the mean of a set of log data
double calculateMean(LogEntry* logEntries, int numEntries) {
    double sum = 0;
    for (int i = 0; i < numEntries; i++) {
        sum += atoi(logEntries[i].level);
    }
    return sum / numEntries;
}

// Function to calculate the standard deviation of a set of log data
double calculateStandardDeviation(LogEntry* logEntries, int numEntries, double mean) {
    double sum = 0;
    for (int i = 0; i < numEntries; i++) {
        sum += pow(atoi(logEntries[i].level) - mean, 2);
    }
    return sqrt(sum / (numEntries - 1));
}

// Function to print the log data and statistics
void printLogData(LogEntry* logEntries, int numEntries, double mean, double standardDeviation) {
    printf("Log Data:\n");
    for (int i = 0; i < numEntries; i++) {
        printf("Timestamp: %s\n", logEntries[i].timestamp);
        printf("Event: %s\n", logEntries[i].event);
        printf("Level: %s\n", logEntries[i].level);
        printf("Message: %s\n", logEntries[i].message);
        printf("--------------------------------\n");
    }
    printf("\nMean: %f\n", mean);
    printf("Standard Deviation: %f\n", standardDeviation);
}

int main() {
    // Initialize variables
    int numEntries = 0;
    LogEntry logEntries[100];
    double mean, standardDeviation;

    // Parse the log data from a file
    parseLogData(stdin, logEntries, &numEntries);

    // Calculate the mean and standard deviation of the log data
    mean = calculateMean(logEntries, numEntries);
    standardDeviation = calculateStandardDeviation(logEntries, numEntries, mean);

    // Print the log data and statistics
    printLogData(logEntries, numEntries, mean, standardDeviation);

    return 0;
}