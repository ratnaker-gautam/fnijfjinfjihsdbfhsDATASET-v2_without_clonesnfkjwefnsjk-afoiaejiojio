//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Macros to set colors for terminal output
#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define YELLOW  "\x1b[33m"
#define BLUE    "\x1b[34m"
#define MAGENTA "\x1b[35m"
#define CYAN    "\x1b[36m"
#define RESET   "\x1b[0m"

// Database of known malicious IPs
char *malicious_ips[] = {
    "192.168.1.1",
    "192.168.1.2",
    "192.168.1.3",
    // ...
};

// Function to check if a given IP address is malicious
int is_malicious_ip(char *ip) {
    for (int i = 0; i < sizeof(malicious_ips) / sizeof(char *); i++) {
        if (strcmp(ip, malicious_ips[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

// Function to handle an intrusion attempt
void handle_intrusion(char *ip) {
    // Log the intrusion attempt
    printf(RED "INTRUSION ATTEMPT FROM IP %s\n" RESET, ip);

    // Generate a random number to determine the severity of the intrusion
    int severity = rand() % 100;

    // Take appropriate action based on the severity of the intrusion
    if (severity < 50) {
        printf(YELLOW "Warning: Low-severity intrusion attempt\n" RESET);
    } else if (severity < 80) {
        printf(MAGENTA "Alert: Medium-severity intrusion attempt\n" RESET);
    } else {
        printf(RED "Critical: High-severity intrusion attempt\n" RESET);
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Continuously monitor for intrusion attempts
    while (1) {
        // Generate a random IP address
        char ip[16];
        sprintf(ip, "%d.%d.%d.%d", rand() % 256, rand() % 256, rand() % 256, rand() % 256);

        // Check if the IP address is malicious
        if (is_malicious_ip(ip)) {
            // Handle the intrusion attempt
            handle_intrusion(ip);
        }
    }

    return 0;
}