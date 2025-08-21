//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define LOG_FILE "log.txt"

struct log_entry {
    char timestamp[20];
    char ip_address[20];
    char request[256];
    int status_code;
    char user_agent[256];
};

int main() {
    FILE *log_file;
    struct log_entry entry;
    char line[MAX_LINE_LENGTH];

    log_file = fopen(LOG_FILE, "r");

    if (log_file == NULL) {
        perror("Error opening log file");
        return 1;
    }

    int total_requests = 0;
    int requests_with_status_code_200 = 0;
    int requests_with_status_code_404 = 0;

    while (fgets(line, MAX_LINE_LENGTH, log_file) != NULL) {
        sscanf(line, "%[^ ] %[^ ] %[^:]:%[^:] %s %d %s",
               entry.timestamp, entry.ip_address, entry.request, &entry.status_code, entry.user_agent);

        total_requests++;

        if (entry.status_code == 200) {
            requests_with_status_code_200++;
        } else if (entry.status_code == 404) {
            requests_with_status_code_404++;
        }
    }

    fclose(log_file);

    printf("Total requests: %d\n", total_requests);
    printf("Requests with status code 200: %d\n", requests_with_status_code_200);
    printf("Requests with status code 404: %d\n", requests_with_status_code_404);

    return 0;
}