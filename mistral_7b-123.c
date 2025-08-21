//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define DELIM " \t\r\n,"

// Define a struct to store log data
typedef struct {
    time_t timestamp;
    float temperature;
    float pressure;
    float humidity;
} LogData;

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        perror("Error opening file");
        return 1;
    }

    int line_count = 0;
    char line[MAX_LINE_LENGTH];
    LogData log_data;

    while (fgets(line, sizeof(line), fp)) {
        line_count++;
        char *token = strtok(line, DELIM);
        if (!token) {
            continue;
        }

        // Parse the timestamp
        size_t len = strlen(token);
        char date_str[len + 1];
        strncpy(date_str, token, len + 1);
        date_str[len] = '\0';
        struct tm tm = {0};
        strptime(date_str, "%Y-%m-%d %H:%M:%S", &tm);
        log_data.timestamp = mktime(&tm);

        token = strtok(NULL, DELIM);
        log_data.temperature = atof(token);

        token = strtok(NULL, DELIM);
        log_data.pressure = atof(token);

        token = strtok(NULL, DELIM);
        log_data.humidity = atof(token);

        // Process log data here
        printf("Line %d: Temperature = %.2f, Pressure = %.2f, Humidity = %.2f\n", line_count, log_data.temperature, log_data.pressure, log_data.humidity);
    }

    fclose(fp);
    return 0;
}