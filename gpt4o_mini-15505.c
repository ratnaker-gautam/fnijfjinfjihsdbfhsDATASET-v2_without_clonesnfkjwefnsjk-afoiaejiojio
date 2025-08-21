//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IP_LENGTH 16
#define MAX_LOG_ENTRIES 1000
#define MAX_COMMON_IP 10

typedef struct {
    char ip[MAX_IP_LENGTH];
    int count;
} IPAddress;

IPAddress ipAddresses[MAX_LOG_ENTRIES];
int totalIPs = 0;

void addOrUpdateIPAddress(const char *ip) {
    for (int i = 0; i < totalIPs; i++) {
        if (strcmp(ipAddresses[i].ip, ip) == 0) {
            ipAddresses[i].count++;
            return;
        }
    }
    
    // If not found, add new IP
    strcpy(ipAddresses[totalIPs].ip, ip);
    ipAddresses[totalIPs].count = 1;
    totalIPs++;
}

int compare(const void *a, const void *b) {
    IPAddress *first = (IPAddress *)a;
    IPAddress *second = (IPAddress *)b;
    return second->count - first->count; // Sort in descending order
}

void printTopIPAddresses() {
    printf("Top %d IP addresses:\n", MAX_COMMON_IP);
    for (int i = 0; i < MAX_COMMON_IP && i < totalIPs; i++) {
        printf("%s: %d\n", ipAddresses[i].ip, ipAddresses[i].count);
    }
}

void analyzeLogFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open log file");
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        char *ip = strtok(line, " "); // Assuming IPs are the first token in each line
        if (ip != NULL) {
            addOrUpdateIPAddress(ip);
        }
    }
    
    fclose(file);

    qsort(ipAddresses, totalIPs, sizeof(IPAddress), compare);
    printTopIPAddresses();
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    
    analyzeLogFile(argv[1]);
    return 0;
}