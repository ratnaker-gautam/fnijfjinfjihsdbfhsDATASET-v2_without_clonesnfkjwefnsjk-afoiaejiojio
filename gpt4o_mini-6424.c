//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define SUSPICIOUS_TERMS 5

const char *suspicious_terms[SUSPICIOUS_TERMS] = {
    "failed password",
    "authentication failure",
    "unauthorized access",
    "segfault",
    "core dump"
};

void log_alert(const char *line) {
    FILE *alert_log = fopen("intrusion_alerts.log", "a");
    if (alert_log) {
        fprintf(alert_log, "ALERT: %s\n", line);
        fclose(alert_log);
    } else {
        fprintf(stderr, "Unable to open alert log.\n");
    }
}

int check_line_for_intrusion(const char *line) {
    for (int i = 0; i < SUSPICIOUS_TERMS; i++) {
        if (strstr(line, suspicious_terms[i]) != NULL) {
            return 1; // Suspicious term found
        }
    }
    return 0; // No suspicious terms found
}

void analyze_log_file(const char *filename) {
    FILE *log_file = fopen(filename, "r");
    char line[MAX_LINE_LENGTH];

    if (!log_file) {
        fprintf(stderr, "Error opening log file: %s\n", filename);
        return;
    }

    while (fgets(line, sizeof(line), log_file)) {
        if (check_line_for_intrusion(line)) {
            printf("Suspicious activity detected: %s", line);
            log_alert(line);
        }
    }

    fclose(log_file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    analyze_log_file(argv[1]);
    printf("Log analysis complete. Check intrusion_alerts.log for any alerts.\n");

    return 0;
}