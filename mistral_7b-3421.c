//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define log file structure
typedef struct {
    char method[8];
    char url[100];
    char client_ip[20];
    char user_agent[100];
    int status_code;
    time_t timestamp;
} LogEntry;

int main(int argc, char *argv[]) {

    // Check command line arguments
    if (argc != 2) {
        printf("Usage: %s <logfile>\n", argv[0]);
        exit(1);
    }

    // Open log file
    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        perror("Error opening logfile");
        exit(1);
    }

    // Initialize counters
    int get_requests = 0;
    int post_requests = 0;
    int total_requests = 0;

    // Parse log file line by line
    char line[1024];
    while (fgets(line, sizeof(line), log_file)) {
        LogEntry entry;

        // Parse log entry fields
        sscanf(line, "%s %s %s %s %s %ld %ld",
            entry.method, sizeof(entry.method),
            entry.url, sizeof(entry.url),
            entry.client_ip, sizeof(entry.client_ip),
            entry.user_agent, sizeof(entry.user_agent),
            &entry.status_code, &entry.timestamp);

        // Update counters based on request method
        if (strcasecmp(entry.method, "GET") == 0) {
            get_requests++;
        } else if (strcasecmp(entry.method, "POST") == 0) {
            post_requests++;
        }
        total_requests++;
    }

    // Close log file
    fclose(log_file);

    // Print analysis results
    printf("\nLog File Analysis Report:\n");
    printf("---------------------------\n");
    printf("Total Requests: %d\n", total_requests);
    printf("GET Requests: %d\n", get_requests);
    printf("POST Requests: %d\n", post_requests);
    printf("Percentage of GET Requests: %.2f%%\n", (float)get_requests / (float)total_requests * 100);
    printf("Percentage of POST Requests: %.2f%%\n", (float)post_requests / (float)total_requests * 100);

    return 0;
}