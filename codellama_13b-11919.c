//Code Llama-13B DATASET v1.0 Category: Intrusion detection system ; Style: imaginative
// Intrusion Detection System
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100
#define MAX_THRESHOLD 10

typedef struct {
    char ip[MAX_LENGTH];
    int count;
    time_t last_access;
} IP_INFO;

int main() {
    IP_INFO ip_info[MAX_LENGTH];
    int i, j;
    char input[MAX_LENGTH];

    // Initialize IP information
    for (i = 0; i < MAX_LENGTH; i++) {
        ip_info[i].count = 0;
        ip_info[i].last_access = 0;
        strcpy(ip_info[i].ip, "");
    }

    // Read input
    while (1) {
        scanf("%s", input);

        // Check if input is an IP address
        if (strlen(input) > 15) {
            // Parse IP address
            char *ip_addr = strtok(input, ":");
            if (ip_addr == NULL) {
                continue;
            }

            // Check if IP is already in list
            int found = 0;
            for (i = 0; i < MAX_LENGTH; i++) {
                if (strcmp(ip_info[i].ip, ip_addr) == 0) {
                    found = 1;
                    break;
                }
            }

            // If IP not found, add it to list
            if (!found) {
                strcpy(ip_info[i].ip, ip_addr);
                ip_info[i].count = 0;
                ip_info[i].last_access = time(NULL);
            }

            // Increment count
            ip_info[i].count++;

            // Check if threshold exceeded
            if (ip_info[i].count > MAX_THRESHOLD) {
                // Send alert
                printf("Intrusion detected from IP %s\n", ip_info[i].ip);
            }
        }
    }

    return 0;
}