//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define LOG_FILE "auth.log"
#define MAX_ATTEMPTS 5
#define SUSPICIOUS_STR "failed"

typedef struct {
    char ip[20];
    int attempts;
} Alert;

void check_log(Alert *alerts, int *alert_count) {
    FILE *file;
    char line[256];
    char ip[20];

    file = fopen(LOG_FILE, "r");
    if (!file) {
        perror("Unable to open log file");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, SUSPICIOUS_STR)) {
            sscanf(line, "%*s %*s %*s %*s %s", ip);
            int found = 0;

            for (int i = 0; i < *alert_count; ++i) {
                if (strcmp(alerts[i].ip, ip) == 0) {
                    alerts[i].attempts++;
                    found = 1;
                    break;
                }
            }

            if (!found) {
                strcpy(alerts[*alert_count].ip, ip);
                alerts[*alert_count].attempts = 1;
                (*alert_count)++;
            }
        }
    }

    fclose(file);
}

void report_alerts(Alert *alerts, int alert_count) {
    printf("\nIntrusion Detection Report:\n");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < alert_count; ++i) {
        if (alerts[i].attempts >= MAX_ATTEMPTS) {
            printf("Suspicious IP: %s | Attempts: %d\n", alerts[i].ip, alerts[i].attempts);
        }
    }
    printf("----------------------------------------------------\n");
}

int main() {
    Alert alerts[100];
    int alert_count = 0;

    // Infinite loop to continue monitoring
    while (1) {
        check_log(alerts, &alert_count);
        report_alerts(alerts, alert_count);
        alert_count = 0; // Reset alert count after reporting

        sleep(10); // Check every 10 seconds
    }

    return 0;
}