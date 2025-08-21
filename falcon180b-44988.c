//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000

typedef struct {
    char ip[16];
    char method[8];
    char path[256];
    char user_agent[512];
    int status_code;
    int bytes_sent;
    time_t timestamp;
} LogEntry;

LogEntry log[MAX_LOG_ENTRIES];
int num_entries = 0;

void add_log_entry(char* ip, char* method, char* path, char* user_agent, int status_code, int bytes_sent) {
    strncpy(log[num_entries].ip, ip, 16);
    strncpy(log[num_entries].method, method, 8);
    strncpy(log[num_entries].path, path, 256);
    strncpy(log[num_entries].user_agent, user_agent, 512);
    log[num_entries].status_code = status_code;
    log[num_entries].bytes_sent = bytes_sent;
    log[num_entries].timestamp = time(NULL);
    num_entries++;
}

void print_log_entry(int index) {
    printf("IP: %s\n", log[index].ip);
    printf("Method: %s\n", log[index].method);
    printf("Path: %s\n", log[index].path);
    printf("User Agent: %s\n", log[index].user_agent);
    printf("Status Code: %d\n", log[index].status_code);
    printf("Bytes Sent: %d\n", log[index].bytes_sent);
    printf("Timestamp: %s\n\n", ctime(&log[index].timestamp));
}

void print_log() {
    printf("Log Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        print_log_entry(i);
    }
}

int main() {
    add_log_entry("192.168.1.1", "GET", "/index.html", "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/58.0.3029.110 Safari/537.3", 200, 1024);
    add_log_entry("192.168.1.2", "POST", "/login.php", "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/58.0.3029.110 Safari/537.3", 200, 2048);
    print_log();
    return 0;
}