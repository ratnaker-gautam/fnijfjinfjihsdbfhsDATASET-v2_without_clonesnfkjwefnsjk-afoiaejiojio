//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct {
    char ip[16];
    char date[32];
    char method[16];
    char url[256];
    int status_code;
} log_entry_t;

int log_entries = 0;
log_entry_t log[MAX_LOG_ENTRIES];

void add_log_entry(const char* ip, const char* date, const char* method, const char* url, int status_code) {
    if (log_entries >= MAX_LOG_ENTRIES) {
        printf("Error: Log is full.\n");
        return;
    }

    strncpy(log[log_entries].ip, ip, 16);
    strncpy(log[log_entries].date, date, 32);
    strncpy(log[log_entries].method, method, 16);
    strncpy(log[log_entries].url, url, 256);
    log[log_entries].status_code = status_code;

    log_entries++;
}

void print_log_entry(int index) {
    if (index < 0 || index >= log_entries) {
        printf("Error: Invalid log entry index.\n");
        return;
    }

    printf("IP: %s\n", log[index].ip);
    printf("Date: %s\n", log[index].date);
    printf("Method: %s\n", log[index].method);
    printf("URL: %s\n", log[index].url);
    printf("Status Code: %d\n\n", log[index].status_code);
}

int main() {
    add_log_entry("192.168.1.1", "2022-01-01 00:00:00", "GET", "/index.html", 200);
    add_log_entry("192.168.1.2", "2022-01-01 00:01:00", "POST", "/login.html", 401);
    add_log_entry("192.168.1.3", "2022-01-01 00:02:00", "PUT", "/settings.html", 403);

    int choice;
    do {
        printf("1. Print log entry by index\n");
        printf("2. Print all log entries\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter log entry index: ");
            int index;
            scanf("%d", &index);
            print_log_entry(index);
            break;

        case 2:
            for (int i = 0; i < log_entries; i++) {
                print_log_entry(i);
            }
            break;

        case 3:
            printf("Exiting...\n");
            break;

        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}