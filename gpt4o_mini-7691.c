//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define PACKET_SIZE 256
#define THRESHOLD 5

typedef struct {
    char sourceIP[16];
    char destinationIP[16];
    char protocol[10];
    time_t timestamp;
} Packet;

typedef struct {
    Packet packets[MAX_LOG_ENTRIES];
    int count;
} Log;

void logPacket(Log *log, Packet *packet) {
    if (log->count < MAX_LOG_ENTRIES) {
        log->packets[log->count] = *packet;
        log->count++;
    } else {
        printf("Log full! Cannot log more packets.\n");
    }
}

void displayLogs(Log *log) {
    printf("\n--- Network Packet Log ---\n");
    for (int i = 0; i < log->count; i++) {
        Packet p = log->packets[i];
        printf("Packet %d: %s -> %s (Protocol: %s) at %s", 
               i + 1, p.sourceIP, p.destinationIP, p.protocol, ctime(&p.timestamp));
    }
}

int detectAnomalies(Log *log) {
    int suspiciousCount = 0;
    for (int i = 0; i < log->count; i++) {
        if (strcmp(log->packets[i].protocol, "ICMP") == 0) {
            suspiciousCount++;
        }
        // Add more anomaly detection rules here as needed
    }
    return suspiciousCount;
}

void monitorNetwork() {
    Log log;
    log.count = 0;

    printf("Starting network monitoring...\n");

    for (int i = 0; i < 20; i++) {
        Packet packet;
        snprintf(packet.sourceIP, sizeof(packet.sourceIP), "192.168.1.%d", rand() % 255);
        snprintf(packet.destinationIP, sizeof(packet.destinationIP), "192.168.1.%d", rand() % 255);
        strcpy(packet.protocol, (rand() % 2 == 0) ? "TCP" : "ICMP");
        packet.timestamp = time(NULL);

        logPacket(&log, &packet);
        sleep(1); // simulated delay for incoming packets
    }

    displayLogs(&log);

    int anomalies = detectAnomalies(&log);
    if (anomalies > THRESHOLD) {
        printf("WARNING: High number of suspicious packets detected!\n");
        printf("Suspicious Packet Count: %d\n", anomalies);
    } else {
        printf("Network activity normal. Suspected anomalies: %d\n", anomalies);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    monitorNetwork();
    return 0;
}