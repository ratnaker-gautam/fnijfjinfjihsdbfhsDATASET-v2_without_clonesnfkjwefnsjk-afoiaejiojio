//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_IPS 100
#define LOG_FILE "auth.log"
#define THRESHOLD 5

typedef struct {
    char ip[16]; // Store the IP address (IPv4)
    int attempts; // Count of failed attempts
} IPRecord;

IPRecord ipRecords[MAX_IPS];
int ipCount = 0;

void loadLogFile(const char *filename);
void checkForIntrusions();
void addOrUpdateIP(const char *ip);
void resetRecords();

int main() {
    printf("Starting Intrusion Detection System...\n");

    // Load the log file content
    loadLogFile(LOG_FILE);

    // Analyze the records for possible intrusions
    checkForIntrusions();

    // Reset all records after the analysis
    resetRecords();

    printf("Intrusion Detection System finished.\n");
    return 0;
}

void loadLogFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        // Simple log line format: 'Failed login attempt from IP: <ip>'
        if (strstr(line, "Failed login attempt from IP:")) {
            char *ipStart = strstr(line, "IP: ");
            if (ipStart) {
                ipStart += 4; // Move pointer to the start of the IP
                char ip[16];
                sscanf(ipStart, "%15s", ip); // Read the IP address
                addOrUpdateIP(ip);
            }
        }
    }
    fclose(file);
}

void addOrUpdateIP(const char *ip) {
    for (int i = 0; i < ipCount; i++) {
        if (strcmp(ipRecords[i].ip, ip) == 0) {
            ipRecords[i].attempts++;
            return;
        }
    }

    // If IP not found, add a new record
    if (ipCount < MAX_IPS) {
        strcpy(ipRecords[ipCount].ip, ip);
        ipRecords[ipCount].attempts = 1;
        ipCount++;
    } else {
        printf("IP record limit reached!\n");
    }
}

void checkForIntrusions() {
    printf("Analyzing login attempts...\n");
    for (int i = 0; i < ipCount; i++) {
        if (ipRecords[i].attempts > THRESHOLD) {
            printf("Alert! Potential intrusion detected from IP: %s with %d failed attempts.\n",
                   ipRecords[i].ip, ipRecords[i].attempts);
        }
    }
}

void resetRecords() {
    memset(ipRecords, 0, sizeof(ipRecords));
    ipCount = 0;
    printf("Resetting IP records.\n");
}