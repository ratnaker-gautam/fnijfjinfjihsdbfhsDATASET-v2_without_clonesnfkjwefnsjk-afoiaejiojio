//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define LOG_FILE "app.log"
#define LINE_SIZE 1024

struct LogEntry {
    time_t timestamp;
    char request[LINE_SIZE];
    char status[10];
};

bool is_digit(char c) {
    return (isdigit(c) || c == ' ');
}

int atoi_skip_whitespace(const char *str) {
    int num = 0;
    while (isspace(*str)) str++;
    while (is_digit(*str)) {
        num = num * 10 + (*str++ - '0');
    }
    return num;
}

int main() {
    FILE *fp;
    struct LogEntry entry;
    int total_requests = 0, successful_requests = 0;
    fp = fopen(LOG_FILE, "r");

    if (fp == NULL) {
        perror("Error opening log file.");
        return 1;
    }

    puts("Analyzing log file...");

    while (fgets(entry.request, LINE_SIZE, fp)) {
        sscanf(entry.request, "%ld %s %s", &entry.timestamp, &entry.status, NULL);
        if (strcmp(entry.status, "200") == 0) {
            successful_requests++;
        }
        total_requests++;
    }

    fclose(fp);

    double success_percentage = (double)successful_requests / total_requests * 100.0;

    printf("\nLog analysis completed!\n");
    printf("Total requests: %d\n", total_requests);
    printf("Successful requests: %d\n", successful_requests);
    printf("Success percentage: %.2f%%\n", success_percentage);

    if (success_percentage >= 95) {
        puts("\nThank you, server, for your hard work!\n");
        puts("You have served us well!\n");
    } else if (success_percentage >= 90) {
        puts("\nYou're doing great, server!\n");
        puts("Keep up the good work!\n");
    } else {
        puts("\nThere's room for improvement, server.\n");
        puts("Let's work together to make things better!\n");
    }

    return 0;
}