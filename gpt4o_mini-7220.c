//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/stat.h>

#define LOG_FILE "network_log.txt"
#define THRESHOLD 5
#define INTERVAL 60

typedef struct {
    char ip[16];
    time_t timestamp;
} Connection;

Connection connections[1000];
int conn_count = 0;

void log_connection(const char* ip) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file) {
        fprintf(file, "%s %ld\n", ip, time(NULL));
        fclose(file);
    }
}

void add_connection(const char* ip) {
    if (conn_count < 1000) {
        strncpy(connections[conn_count].ip, ip, 15);
        connections[conn_count].timestamp = time(NULL);
        conn_count++;
    }
}

int count_connections_in_interval(const char* ip, time_t interval) {
    int count = 0;
    time_t now = time(NULL);
    for (int i = 0; i < conn_count; i++) {
        if (strcmp(connections[i].ip, ip) == 0 && 
            (now - connections[i].timestamp) <= interval) {
            count++;
        }
    }
    return count;
}

void analyze_logs() {
    FILE *file = fopen(LOG_FILE, "r");
    if (!file) {
        perror("Could not open log file");
        return;
    }

    char ip[16];
    time_t timestamp;
    while (fscanf(file, "%s %ld\n", ip, &timestamp) != EOF) {
        add_connection(ip);
    }
    fclose(file);
}

void detect_intrusions() {
    for (int i = 0; i < conn_count; i++) {
        int count = count_connections_in_interval(connections[i].ip, INTERVAL);
        if (count > THRESHOLD) {
            printf("Intrusion detected from IP: %s with %d connections in the last %d seconds!\n",
                   connections[i].ip, count, INTERVAL);
        }
    }
}

void clear_logs() {
    FILE *file = fopen(LOG_FILE, "w");
    if (file) {
        fclose(file);
    }
}

int main() {
    clear_logs();
    
    // Simulate network activity (In a real system, this would be dynamic)
    const char* simulated_ips[] = {
        "192.168.1.1", "192.168.1.2", "192.168.1.1", 
        "192.168.1.3", "192.168.1.1", "192.168.1.1",
        "192.168.1.2", "192.168.1.1", "192.168.1.4", 
        "192.168.1.2", "192.168.1.4", "192.168.1.1",
        "192.168.1.4", "192.168.1.2", "192.168.1.1"
    };
    
    // Log simulated connections
    for (int i = 0; i < 15; i++) {
        log_connection(simulated_ips[i]);
        sleep(1); // Simulate delay between connections
    }

    analyze_logs();
    detect_intrusions();
    
    return 0;
}