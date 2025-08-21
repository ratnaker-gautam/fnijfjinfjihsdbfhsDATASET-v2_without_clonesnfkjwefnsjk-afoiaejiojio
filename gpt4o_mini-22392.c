//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TRAFFIC_HISTORY 100
#define IP_SIZE 16
#define THRESHOLD 5

typedef struct {
    char ip[IP_SIZE];
    int packet_count;
    time_t last_seen;
} TrafficEntry;

TrafficEntry traffic_history[MAX_TRAFFIC_HISTORY];
int history_count = 0;

void log_alert(const char *ip) {
    time_t now;
    time(&now);
    printf("ALERT: Intrusion detected from IP %s at %s", ip, ctime(&now));
}

void record_traffic(char *ip) {
    for (int i = 0; i < history_count; i++) {
        if (strcmp(traffic_history[i].ip, ip) == 0) {
            traffic_history[i].packet_count++;
            traffic_history[i].last_seen = time(NULL);

            if (traffic_history[i].packet_count > THRESHOLD) {
                log_alert(ip);
            }
            return;
        }
    }
    
    if (history_count < MAX_TRAFFIC_HISTORY) {
        strncpy(traffic_history[history_count].ip, ip, IP_SIZE);
        traffic_history[history_count].packet_count = 1;
        traffic_history[history_count].last_seen = time(NULL);
        history_count++;
    } else {
        printf("Warning: Traffic history full, cannot record new IP: %s\n", ip);
    }
}

void monitor_traffic() {
    char simulated_ips[][IP_SIZE] = {
        "192.168.1.1", "192.168.1.2", "192.168.1.3", 
        "10.0.0.1", "10.0.0.2", "10.0.0.3", 
        "172.16.0.1", "172.16.0.2", "10.0.0.1" // 10.0.0.1 is suspicious
    };

    for (int i = 0; i < 20; i++) {
        int random_ip_index = rand() % (sizeof(simulated_ips) / IP_SIZE);
        printf("Monitoring traffic from IP: %s\n", simulated_ips[random_ip_index]);
        record_traffic(simulated_ips[random_ip_index]);
        sleep(1); // Simulating delay for incoming traffic
    }
}

int main() {
    srand(time(NULL));
    printf("=====================================\n");
    printf("   CYBERPUNK INTRUSION DETECTION    \n");
    printf("=====================================\n");

    monitor_traffic();

    printf("Traffic monitoring completed.\n");
    printf("Traffic history:\n");

    for (int i = 0; i < history_count; i++) {
        printf("IP: %s, Packets: %d, Last seen: %s", 
            traffic_history[i].ip, 
            traffic_history[i].packet_count, 
            ctime(&traffic_history[i].last_seen));
    }

    return 0;
}