//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define MAX_ALERT_SIZE 50

typedef struct {
    char ip[16];
    char date[20];
    char time[10];
    char request[100];
} log_entry;

typedef struct {
    char ip[16];
    char date[20];
    char time[10];
    char alert[50];
} alert_entry;

log_entry log[MAX_LOG_SIZE];
alert_entry alert[MAX_ALERT_SIZE];
int log_count = 0;
int alert_count = 0;

void log_event(char* ip, char* request) {
    strcpy(log[log_count].ip, ip);
    strcpy(log[log_count].request, request);
    time_t now = time(NULL);
    strftime(log[log_count].date, 20, "%Y-%m-%d", localtime(&now));
    strftime(log[log_count].time, 10, "%H:%M:%S", localtime(&now));
    log_count++;
}

void check_for_intrusion(char* ip, char* request) {
    // Check for known intrusion patterns
    if (strstr(request, "admin")!= NULL) {
        strcpy(alert[alert_count].ip, ip);
        strcpy(alert[alert_count].alert, "Possible admin login attempt");
        alert_count++;
    }
}

void print_alerts() {
    if (alert_count == 0) {
        printf("No alerts\n");
    } else {
        printf("Alerts:\n");
        for (int i = 0; i < alert_count; i++) {
            printf("%s: %s\n", alert[i].ip, alert[i].alert);
        }
    }
}

void print_log() {
    if (log_count == 0) {
        printf("No log entries\n");
    } else {
        printf("Log:\n");
        for (int i = 0; i < log_count; i++) {
            printf("%s - %s %s - %s\n", log[i].ip, log[i].date, log[i].time, log[i].request);
        }
    }
}

int main() {
    log_event("192.168.1.1", "GET /index.html");
    log_event("192.168.1.2", "POST /login.php");
    check_for_intrusion("192.168.1.2", "POST /login.php");
    print_log();
    print_alerts();
    return 0;
}