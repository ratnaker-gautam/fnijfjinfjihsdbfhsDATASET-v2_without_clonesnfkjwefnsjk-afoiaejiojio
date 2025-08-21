//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_LOG_FILES 10
#define MAX_KEYWORDS 5
#define BUFFER_SIZE 1024

void alert(const char *keyword, const char *filename) {
    printf("Alert! Keyword '%s' found in file '%s'\n", keyword, filename);
}

int check_file(const char *filename, const char *keywords[], int keyword_count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        for (int i = 0; i < keyword_count; i++) {
            if (strstr(buffer, keywords[i]) != NULL) {
                alert(keywords[i], filename);
            }
        }
    }

    fclose(file);
    return 0;
}

void monitor_logs(const char *log_files[], const char *keywords[], int log_count, int keyword_count) {
    while (1) {
        for (int i = 0; i < log_count; i++) {
            if (check_file(log_files[i], keywords, keyword_count) != 0) {
                fprintf(stderr, "Error checking file: %s\n", log_files[i]);
            }
        }
        sleep(10); // Sleep for 10 seconds before the next check
    }
}

int main(int argc, char *argv[]) {
    const char *log_files[MAX_LOG_FILES] = {
        "/var/log/auth.log",
        "/var/log/syslog",
        "/var/log/secure",
        "/var/log/messages"
    };

    const char *keywords[MAX_KEYWORDS] = {
        "Failed password",
        "Invalid user",
        "Access denied",
        "authentication failure",
        "unauthorized"
    };

    int log_count = 4;    // Number of log files to monitor
    int keyword_count = 5; // Number of keywords to check

    printf("Starting Intrusion Detection System...\n");
    monitor_logs(log_files, keywords, log_count, keyword_count);

    return 0;
}