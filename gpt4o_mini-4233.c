//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define LOG_FILE "system.log"
#define MAX_KEYWORDS 10
#define BUFFER_SIZE 256

struct IntrusionDetection {
    char keywords[MAX_KEYWORDS][BUFFER_SIZE];
    int keyword_count;
    FILE *log_file;
};

void initialize_ids(struct IntrusionDetection *ids) {
    strcpy(ids->keywords[0], "failed password");
    strcpy(ids->keywords[1], "unauthorized");
    strcpy(ids->keywords[2], "suspicious");
    strcpy(ids->keywords[3], "access denied");
    strcpy(ids->keywords[4], "login attempt");
    ids->keyword_count = 5;
    
    ids->log_file = fopen(LOG_FILE, "r");
    if (ids->log_file == NULL) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }
}

void clean_up(struct IntrusionDetection *ids) {
    fclose(ids->log_file);
}

int detect_intrusion(struct IntrusionDetection *ids) {
    char buffer[BUFFER_SIZE];
    int intrusion_detected = 0;

    while (fgets(buffer, sizeof(buffer), ids->log_file) != NULL) {
        for (int i = 0; i < ids->keyword_count; i++) {
            if (strstr(buffer, ids->keywords[i]) != NULL) {
                printf("Intrusion detected: %s", buffer);
                intrusion_detected = 1;
            }
        }
    }
    return intrusion_detected;
}

void log_intrusion(int detected) {
    if (detected) {
        FILE *alert_file = fopen("alert.log", "a");
        if (alert_file != NULL) {
            fprintf(alert_file, "Intrusion detected at %ld\n", time(NULL));
            fclose(alert_file);
        } else {
            perror("Error opening alert file");
        }
    }
}

int main() {
    struct IntrusionDetection ids;
    
    initialize_ids(&ids);
    
    int detected = detect_intrusion(&ids);
    
    log_intrusion(detected);
    
    clean_up(&ids);
    
    return EXIT_SUCCESS;
}