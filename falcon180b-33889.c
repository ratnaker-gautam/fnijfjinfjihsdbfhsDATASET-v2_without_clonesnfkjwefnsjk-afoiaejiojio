//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100
#define MAX_PATTERNS 10
#define MAX_PATTERN_LEN 50

// Struct to hold pattern and its corresponding action
typedef struct {
    char pattern[MAX_PATTERN_LEN];
    void (*action)(char *);
} Pattern;

// Function prototypes
void log_intrusion(char *message);
void block_ip(char *ip);
void alert_admin(char *message);

// Global list of patterns to watch for
Pattern patterns[MAX_PATTERNS] = {
    {"admin", block_ip},
    {"root", block_ip},
    {"password", log_intrusion},
    {"credit card", log_intrusion}
};

// Function to log an intrusion attempt
void log_intrusion(char *message) {
    printf("Intrusion attempt detected: %s\n", message);
}

// Function to block an IP address
void block_ip(char *ip) {
    printf("Blocking IP address: %s\n", ip);
}

// Function to alert the system administrator
void alert_admin(char *message) {
    printf("Alerting system administrator: %s\n", message);
}

// Function to match input against patterns and execute corresponding actions
void match_patterns(char *input) {
    int i;
    for (i = 0; i < MAX_PATTERNS; i++) {
        if (strstr(input, patterns[i].pattern)) {
            (*patterns[i].action)(input);
            break;
        }
    }
}

// Main function to process incoming data
int main() {
    char input[MAX_STR_LEN];
    while (fgets(input, MAX_STR_LEN, stdin)) {
        match_patterns(input);
    }
    return 0;
}