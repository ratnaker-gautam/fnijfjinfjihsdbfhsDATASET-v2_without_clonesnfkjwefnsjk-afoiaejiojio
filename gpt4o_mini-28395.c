//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define LOG_FILE "/var/log/auth.log"
#define SUSPICIOUS_USER "malicious_user"
#define SLEEP_TIME 5
#define NOTIFY_EMAIL "admin@example.com"
#define MAX_LENGTH 256

void check_log_for_suspicious_activity() {
    FILE *file = fopen(LOG_FILE, "r");
    if (!file) {
        fprintf(stderr, "Error: Unable to open log file %s\n", LOG_FILE);
        exit(EXIT_FAILURE);
    }

    char line[MAX_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, SUSPICIOUS_USER) != NULL) {
            fprintf(stdout, "Alert! Suspicious activity detected: %s\n", line);
            send_alert(NOTIFY_EMAIL, line);
        }
    }
    fclose(file);
}

void send_alert(const char *email, const char *message) {
    char command[MAX_LENGTH];
    snprintf(command, sizeof(command), "echo '%s' | mail -s 'Suspicious Activity Alert' %s", message, email);
    system(command);
}

void monitor_processes() {
    FILE *fp;
    char command[MAX_LENGTH];
    char buffer[MAX_LENGTH];

    snprintf(command, sizeof(command), "ps -eo user,comm");

    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(EXIT_FAILURE);
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, SUSPICIOUS_USER) != NULL) {
            fprintf(stdout, "Alert! Unauthorized process running: %s\n", buffer);
            send_alert(NOTIFY_EMAIL, buffer);
        }
    }

    pclose(fp);
}

int main() {
    fprintf(stdout, "System Monitor Initialized. Running in paranoid mode...\n");

    while (1) {
        time_t now = time(NULL);
        fprintf(stdout, "Checking for suspicious activity at %s", ctime(&now));
        
        check_log_for_suspicious_activity();
        monitor_processes();
        
        fprintf(stdout, "End of check. Sleeping for %d seconds...\n", SLEEP_TIME);
        sleep(SLEEP_TIME);
    }

    return 0;
}