//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define MAX_LOG_SIZE 1024
#define MAX_EVENT_SIZE 256
#define MAX_CONNECTIONS 100
#define THRESHOLD_FAILED_LOGINS 3

typedef struct {
    char ip[16];
    int failed_login_attempts;
    time_t last_access;
} Connection;

Connection connections[MAX_CONNECTIONS];
int connection_count = 0;

void log_event(const char* message) {
    FILE *log_file = fopen("ids_log.txt", "a");
    if (log_file) {
        time_t now = time(NULL);
        fprintf(log_file, "%s: %s\n", ctime(&now), message);
        fclose(log_file);
    } else {
        perror("Could not open log file");
    }
}

void register_connection(const char* ip) {
    for (int i = 0; i < connection_count; i++) {
        if (strcmp(connections[i].ip, ip) == 0) {
            connections[i].last_access = time(NULL);
            connections[i].failed_login_attempts++;
            // Log suspicious activity
            if (connections[i].failed_login_attempts >= THRESHOLD_FAILED_LOGINS) {
                char log_msg[MAX_EVENT_SIZE];
                snprintf(log_msg, sizeof(log_msg), "Suspicious: IP %s exceeded failed login attempts (%d)", ip, connections[i].failed_login_attempts);
                log_event(log_msg);
            }
            return;
        }
    }

    // New connection
    if (connection_count < MAX_CONNECTIONS) {
        strcpy(connections[connection_count].ip, ip);
        connections[connection_count].last_access = time(NULL);
        connections[connection_count].failed_login_attempts = 1;
        connection_count++;
    } else {
        log_event("Maximum connections reached, unable to register new IP.");
    }
}

bool detect_intrusion(const char* ip) {
    for (int i = 0; i < connection_count; i++) {
        if (strcmp(connections[i].ip, ip) == 0) {
            return connections[i].failed_login_attempts >= THRESHOLD_FAILED_LOGINS;
        }
    }
    return false;
}

void reset_connection(const char* ip) {
    for (int i = 0; i < connection_count; i++) {
        if (strcmp(connections[i].ip, ip) == 0) {
            connections[i].failed_login_attempts = 0;
            return;
        }
    }
    log_event("Attempted to reset non-existent connection.");
}

void display_connections() {
    printf("Current connections (IP: Failed Logins):\n");
    for (int i = 0; i < connection_count; i++) {
        printf("%s: %d\n", connections[i].ip, connections[i].failed_login_attempts);
    }
}

void surveil_neighborhood() {
    // Simulate surveillance over a time period
    printf("Surveillance initiated...\n");
    for (int i = 0; i < 10; i++) {
        char test_ip[16];
        snprintf(test_ip, sizeof(test_ip), "192.168.1.%d", rand() % 256);
        printf("Monitoring IP: %s\n", test_ip);
        register_connection(test_ip);
        if (detect_intrusion(test_ip)) {
            printf("Intrusion detected from IP: %s\n", test_ip);
        }
        sleep(1); // Simulate time delay
    }
}

int main() {
    srand(time(NULL));
    log_event("Intrusion Detection System initialized in post-apocalyptic world.");

    while (true) {
        surveil_neighborhood();
        display_connections();
        printf("Do you want to reset connections? (1 for Yes, 0 for No): ");
        int reset;
        scanf("%d", &reset);
        if (reset == 1) {
            char ip[16];
            printf("Enter IP to reset: ");
            scanf("%s", ip);
            reset_connection(ip);
            char log_msg[MAX_EVENT_SIZE];
            snprintf(log_msg, sizeof(log_msg), "Reset attempted on IP: %s", ip);
            log_event(log_msg);
        }
        sleep(3); // Wait before next iteration
    }

    return 0;
}