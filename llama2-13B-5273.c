//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <termios.h>
#include <utime.h>

#define MAX_LINE_LEN 1024
#define MAX_LOG_SIZE 1024 * 1024 * 10

void print_stats(char *log_file_name) {
    int fd, i, j, k, l;
    char line[MAX_LINE_LEN];
    char *token;
    long int total_requests = 0, total_successful_requests = 0, total_failed_requests = 0;
    long int total_time_spent = 0;
    struct timespec start, end;

    if ((fd = open(log_file_name, O_RDONLY)) == -1) {
        perror("Error opening log file");
        return;
    }

    // Get the current time
    clock_gettime(CLOCK_MONOTONIC, &start);

    // Read the log file line by line
    while (read(fd, line, MAX_LINE_LEN) > 0) {
        // Tokenize the line
        token = strtok(line, " ");
        while (token != NULL) {
            // Extract the request type and the response code
            if (strcmp(token, "GET") == 0) {
                total_requests++;
                token = strtok(NULL, " ");
                if (strcmp(token, "200") == 0) {
                    total_successful_requests++;
                } else {
                    total_failed_requests++;
                }
            }
            token = strtok(NULL, " ");
        }
        // Calculate the time spent on this request
        clock_gettime(CLOCK_MONOTONIC, &end);
        total_time_spent += (end.tv_sec - start.tv_sec) * 1000000 + (end.tv_nsec - start.tv_nsec) / 1000;
    }

    // Print the statistics
    printf("Log Analysis Report\n");
    printf("--------------------\n");
    printf("Total Requests: %ld\n", total_requests);
    printf("Successful Requests: %ld (%.2f%% of total requests)\n", total_successful_requests, (double)total_successful_requests / (double)total_requests * 100);
    printf("Failed Requests: %ld (%.2f%% of total requests)\n", total_failed_requests, (double)total_failed_requests / (double)total_requests * 100);
    printf("Average Request Time: %ld.%.3f ms\n", total_time_spent / total_requests, (double)total_time_spent / (double)total_requests * 1000);

    close(fd);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <log_file_name>\n", argv[0]);
        return 1;
    }

    char *log_file_name = argv[1];
    print_stats(log_file_name);

    return 0;
}