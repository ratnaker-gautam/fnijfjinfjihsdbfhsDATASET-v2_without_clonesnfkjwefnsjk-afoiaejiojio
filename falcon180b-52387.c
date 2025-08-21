//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void process_log_file(FILE *log_file, int *total_requests, int *total_errors, int *unique_ips);
void analyze_log_data(int total_requests, int total_errors, int unique_ips);

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        exit(1);
    }

    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    int total_requests = 0;
    int total_errors = 0;
    int unique_ips = 0;

    process_log_file(log_file, &total_requests, &total_errors, &unique_ips);

    fclose(log_file);

    analyze_log_data(total_requests, total_errors, unique_ips);

    return 0;
}

void process_log_file(FILE *log_file, int *total_requests, int *total_errors, int *unique_ips) {
    char line[512];
    while (fgets(line, sizeof(line), log_file)!= NULL) {
        char *request_method = strtok(line, " ");
        if (request_method == NULL) {
            continue;
        }

        char *request_path = strtok(NULL, " ");
        if (request_path == NULL) {
            continue;
        }

        char *status_code_str = strtok(NULL, " ");
        if (status_code_str == NULL) {
            continue;
        }

        int status_code = atoi(status_code_str);
        if (status_code >= 400) {
            (*total_errors)++;
        }

        (*total_requests)++;

        char *ip_address = strtok(NULL, " ");
        if (ip_address == NULL) {
            continue;
        }

        (*unique_ips)++;
    }
}

void analyze_log_data(int total_requests, int total_errors, int unique_ips) {
    float error_rate = (float)total_errors / total_requests * 100.0;
    printf("Total requests: %d\n", total_requests);
    printf("Total errors: %d (%.2f%%)\n", total_errors, error_rate);
    printf("Unique IPs: %d\n", unique_ips);
}