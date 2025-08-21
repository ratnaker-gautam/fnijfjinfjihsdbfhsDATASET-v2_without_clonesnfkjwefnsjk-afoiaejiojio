//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define LOG_FILE "system_logs.txt"
#define MAX_PATTERNS 5
#define BUFFER_SIZE 256

typedef struct {
    char pattern[BUFFER_SIZE];
} DetectionPattern;

typedef struct {
    DetectionPattern patterns[MAX_PATTERNS];
    int count;
} IntrusionDetectionSystem;

// Function to initialize the intrusion detection system with patterns
void init_ids(IntrusionDetectionSystem *ids) {
    strcpy(ids->patterns[0].pattern, "Failed password for invalid user");
    strcpy(ids->patterns[1].pattern, "Accepted password for");
    strcpy(ids->patterns[2].pattern, "Potential SSH brute force");
    strcpy(ids->patterns[3].pattern, "bash: -c: line");
    strcpy(ids->patterns[4].pattern, "connection reset by");
    ids->count = MAX_PATTERNS;
}

// Function to check log entries against the detection patterns
void check_logs(IntrusionDetectionSystem *ids) {
    FILE *file = fopen(LOG_FILE, "r");
    if (file == NULL) {
        perror("Could not open log file");
        return;
    }

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, sizeof(buffer), file)) {
        for (int i = 0; i < ids->count; i++) {
            if (strstr(buffer, ids->patterns[i].pattern)) {
                printf("Intrusion Alert: Detected pattern -> %s\n", ids->patterns[i].pattern);
                printf("Log Entry: %s", buffer);
                break; // No need to check against other patterns
            }
        }
    }
    fclose(file);
}

// Main function
int main() {
    IntrusionDetectionSystem ids;
    init_ids(&ids);

    printf("Intrusion Detection System started.\n");

    // Infinite loop to monitor logs every 10 seconds
    while (1) {
        printf("Checking logs...\n");
        check_logs(&ids);
        sleep(10); // Sleep for 10 seconds before checking again
    }

    return 0;
}