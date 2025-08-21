//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define LOGFILE "ids_log.txt"
#define MAX_LOG_SIZE 1024
#define MAX_RULES 10

typedef struct {
    char rule[256];
} Rule;

Rule rules[MAX_RULES];
int rule_count = 0;

void load_rules(const char *filename) {
    FILE *file = fopen(filename, "r");
    char buffer[256];
    
    if (file) {
        while (fgets(buffer, sizeof(buffer), file) && rule_count < MAX_RULES) {
            buffer[strcspn(buffer, "\n")] = '\0'; // Remove newline character
            strcpy(rules[rule_count].rule, buffer);
            rule_count++;
        }
        fclose(file);
    } else {
        perror("Error opening rules file");
    }
}

void log_event(const char *event) {
    FILE *log = fopen(LOGFILE, "a");
    if (log) {
        time_t now = time(NULL);
        fprintf(log, "[%s] %s\n", ctime(&now), event);
        fclose(log);
    } else {
        perror("Error opening log file");
    }
}

int detect_intrusion(const char *data) {
    for (int i = 0; i < rule_count; i++) {
        if (strstr(data, rules[i].rule) != NULL) {
            return 1; // Intrusion detected
        }
    }
    return 0; // No intrusion
}

void monitor_activity() {
    char buffer[512];
    FILE *input = fopen("/var/log/syslog", "r");
    if (!input) {
        perror("Error opening syslog");
        return;
    }
    fseek(input, 0, SEEK_END); // Go to the end of the file

    while (1) {
        while (fgets(buffer, sizeof(buffer), input) != NULL) {
            if (detect_intrusion(buffer)) {
                log_event(buffer);
                printf("Intrusion detected: %s\n", buffer);
            }
        }
        fflush(stdout);
        usleep(500000); // Sleep for 0.5 seconds
    }
    fclose(input);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <rules_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    load_rules(argv[1]);
    printf("Loaded %d rules.\n", rule_count);
    monitor_activity();

    return EXIT_SUCCESS;
}