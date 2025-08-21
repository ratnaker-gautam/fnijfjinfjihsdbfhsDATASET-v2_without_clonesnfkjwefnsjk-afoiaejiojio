//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define LOG_FILE "ids_log.txt"
#define MAX_RULES 100
#define MAX_RULE_LENGTH 256
#define MAX_LINE_LENGTH 512

typedef struct {
    char rules[MAX_RULES][MAX_RULE_LENGTH];
    int rule_count;
} RuleSet;

RuleSet rules;

void load_rules(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open rules file");
        exit(EXIT_FAILURE);
    }
    rules.rule_count = 0;

    while (fgets(rules.rules[rules.rule_count], MAX_RULE_LENGTH, file) != NULL) {
        rules.rules[rules.rule_count][strcspn(rules.rules[rules.rule_count], "\n")] = 0; // Remove newline
        rules.rule_count++;
        if (rules.rule_count >= MAX_RULES) break;
    }
    fclose(file);
}

void log_alert(const char *alert_message) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (!log_file) {
        perror("Failed to open log file");
        return;
    }
    fprintf(log_file, "%s\n", alert_message);
    fclose(log_file);
}

void check_suspicious_activity(const char *log_line) {
    for (int i = 0; i < rules.rule_count; i++) {
        if (strstr(log_line, rules.rules[i]) != NULL) {
            char alert_message[MAX_LINE_LENGTH];
            snprintf(alert_message, sizeof(alert_message), "ALERT: %s detected in log: %s", rules.rules[i], log_line);
            log_alert(alert_message);
            break;
        }
    }
}

void monitor_log_file(const char *log_file_path) {
    int fd = open(log_file_path, O_RDONLY);
    if (fd < 0) {
        perror("Failed to open log file for monitoring");
        exit(EXIT_FAILURE);
    }
    
    char buffer[MAX_LINE_LENGTH];
    off_t offset = 0;

    while (1) {
        lseek(fd, offset, SEEK_SET);
        ssize_t bytes_read = read(fd, buffer, sizeof(buffer) - 1);

        if (bytes_read < 0) {
            perror("Failed to read log file");
            close(fd);
            exit(EXIT_FAILURE);
        }

        if (bytes_read > 0) {
            buffer[bytes_read] = '\0';
            char *line = strtok(buffer, "\n");
            while (line != NULL) {
                check_suspicious_activity(line);
                line = strtok(NULL, "\n");
            }
        }
        
        offset += bytes_read;
        sleep(1); // Check for new entries every second
    }

    close(fd);
}

void signal_handler(int signal) {
    if (signal == SIGINT) {
        printf("Shutting down the Intrusion Detection System...\n");
        exit(EXIT_SUCCESS);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <rules_file> <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    signal(SIGINT, signal_handler);
    load_rules(argv[1]);
    monitor_log_file(argv[2]);

    return EXIT_SUCCESS;
}