//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_LOGS 100
#define IP_LENGTH 16

typedef struct {
    char src_ip[IP_LENGTH];
    int port;
    char payload[256];
} Connection;

typedef struct {
    Connection logs[MAX_LOGS];
    int index;
} LogManager;

LogManager log_manager = { .index = 0 };

void log_connection(const char* ip, int port, const char* payload) {
    if (log_manager.index >= MAX_LOGS) {
        printf("Log capacity reached, unable to log new connections.\n");
        return;
    }
    strncpy(log_manager.logs[log_manager.index].src_ip, ip, IP_LENGTH);
    log_manager.logs[log_manager.index].port = port;
    strncpy(log_manager.logs[log_manager.index].payload, payload, 256);
    log_manager.index++;
}

bool is_malicious(const char* ip, const char* payload) {
    // Criteria for a malicious IP Address
    if (strcmp(ip, "192.168.1.100") == 0 || strcmp(ip, "10.0.0.5") == 0) {
        return true;
    }
    // Checking for suspicious payloads
    if (strstr(payload, "DROP TABLE") != NULL || strstr(payload, "DELETE FROM") != NULL) {
        return true;
    }
    return false;
}

void analyze_connection(const char* ip, int port, const char* payload) {
    printf("Analyzing connection from %s on port %d...\n", ip, port);
    if (is_malicious(ip, payload)) {
        printf("Connection identified as malicious!\n");
        log_connection(ip, port, payload);
    } else {
        printf("Connection appears safe. Allowing through the pipeline.\n");
    }
}

void display_logs() {
    printf("\n--- Connection Logs ---\n");
    for (int i = 0; i < log_manager.index; i++) {
        printf("IP: %s, Port: %d, Payload: \"%s\"\n", 
               log_manager.logs[i].src_ip, 
               log_manager.logs[i].port, 
               log_manager.logs[i].payload);
    }
}

int main() {
    printf("Sherlock Holmes: The Case of the Malicious Connections\n");

    // Mocking some incoming connections
    analyze_connection("192.168.1.100", 8080, "SELECT * FROM users;");
    analyze_connection("192.168.1.101", 9090, "DROP TABLE users;");
    analyze_connection("10.0.0.1", 80, "GET /home");
    analyze_connection("10.0.0.5", 443, "DELETE FROM users;");
    analyze_connection("172.16.0.5", 22, "SSH Connection Request");

    display_logs();

    return 0;
}