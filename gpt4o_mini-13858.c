//GPT-4o-mini DATASET v1.0 Category: Network Ping Test ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BUFFER 1024
#define DEFAULT_COUNT 4
#define DEFAULT_TIMEOUT 1
#define DEFAULT_SIZE 64

void print_usage() {
    printf("Usage: ping_test <hostname> [options]\n");
    printf("Options:\n");
    printf("  -c <count>     Number of pings (default: %d)\n", DEFAULT_COUNT);
    printf("  -t <timeout>   Timeout in seconds (default: %d)\n", DEFAULT_TIMEOUT);
    printf("  -s <size>      Size of packets in bytes (default: %d)\n", DEFAULT_SIZE);
    printf("  -h             Show this help message\n");
}

void parse_arguments(int argc, char *argv[], char *hostname, int *count, int *timeout, int *size) {
    int opt;
    *count = DEFAULT_COUNT;
    *timeout = DEFAULT_TIMEOUT;
    *size = DEFAULT_SIZE;

    while ((opt = getopt(argc, argv, "c:t:s:h")) != -1) {
        switch(opt) {
            case 'c':
                *count = atoi(optarg);
                break;
            case 't':
                *timeout = atoi(optarg);
                break;
            case 's':
                *size = atoi(optarg);
                break;
            case 'h':
                print_usage();
                exit(EXIT_SUCCESS);
            default:
                print_usage();
                exit(EXIT_FAILURE);
        }
    }

    if (optind < argc) {
        strcpy(hostname, argv[optind]);
    } else {
        fprintf(stderr, "Error: hostname not specified.\n");
        print_usage();
        exit(EXIT_FAILURE);
    }
}

void execute_ping(const char *hostname, int count, int timeout, int size) {
    char command[MAX_BUFFER];
    snprintf(command, sizeof(command), "ping -c %d -W %d -s %d %s", count, timeout, size, hostname);
    
    printf("Executing command: %s\n", command);
    
    int result = system(command);
    if (result == -1) {
        perror("Error executing ping command");
    } else if (result == 0) {
        printf("Ping was successful for %s\n", hostname);
    } else {
        printf("Ping command failed for %s with exit code %d\n", hostname, result);
    }
}

int main(int argc, char *argv[]) {
    char hostname[MAX_BUFFER];
    int count, timeout, size;

    parse_arguments(argc, argv, hostname, &count, &timeout, &size);
    
    printf("Pinging %s:\n", hostname);
    printf("  Count: %d\n", count);
    printf("  Timeout: %d sec\n", timeout);
    printf("  Packet Size: %d bytes\n", size);

    execute_ping(hostname, count, timeout, size);
    
    return 0;
}