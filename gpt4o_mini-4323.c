//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_LEVELS 3

typedef struct {
    char level[10];
    int count;
} LogLevelCount;

void parse_log_line(const char *line, LogLevelCount *logCounts);
void generate_report(LogLevelCount *logCounts, int logLevelCount);
void filter_logs_by_time(FILE *file, const char *startTime, const char *endTime);

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    LogLevelCount logCounts[MAX_LOG_LEVELS] = {{"INFO", 0}, {"WARNING", 0}, {"ERROR", 0}};
    int logLevelCount = 3;

    // Open the log file
    file = fopen("sample.log", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read the log lines and count occurrences of each log level
    while (fgets(line, sizeof(line), file)) {
        parse_log_line(line, logCounts);
    }

    fclose(file);

    // Generate a report
    generate_report(logCounts, logLevelCount);

    // Optional: Filter logs (This is just an example with hardcoded times)
    printf("\nFiltering logs from 2023-01-01 00:00:00 to 2023-12-31 23:59:59:\n");
    file = fopen("sample.log", "r");
    if (file) {
        filter_logs_by_time(file, "2023-01-01 00:00:00", "2023-12-31 23:59:59");
        fclose(file);
    } else {
        perror("Error opening file for filtering");
    }

    return EXIT_SUCCESS;
}

void parse_log_line(const char *line, LogLevelCount *logCounts) {
    if (strstr(line, "INFO")) {
        logCounts[0].count++;
    } else if (strstr(line, "WARNING")) {
        logCounts[1].count++;
    } else if (strstr(line, "ERROR")) {
        logCounts[2].count++;
    }
}

void generate_report(LogLevelCount *logCounts, int logLevelCount) {
    printf("Log Level Analysis Report:\n");
    printf("---------------------------\n");
    for (int i = 0; i < logLevelCount; i++) {
        printf("%s: %d\n", logCounts[i].level, logCounts[i].count);
    }
}

void filter_logs_by_time(FILE *file, const char *startTime, const char *endTime) {
    char line[MAX_LINE_LENGTH];
    struct tm startTm, endTm, logTm;
    
    // Convert string time to struct tm
    strptime(startTime, "%Y-%m-%d %H:%M:%S", &startTm);
    strptime(endTime, "%Y-%m-%d %H:%M:%S", &endTm);
    
    // Print logs that fall within the specified time range
    while (fgets(line, sizeof(line), file)) {
        // Assuming the date is at the start of the line in "YYYY-MM-DD HH:MM:SS" format
        char logDate[20];
        strncpy(logDate, line, 19);
        logDate[19] = '\0';

        strptime(logDate, "%Y-%m-%d %H:%M:%S", &logTm);
        
        // Compare log date with start and end dates
        if (difftime(mktime(&logTm), mktime(&startTm)) >= 0 && difftime(mktime(&endTm), mktime(&logTm)) >= 0) {
            printf("%s", line);
        }
    }
}