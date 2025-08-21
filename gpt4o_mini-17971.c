//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>

/* Define a structure for network packets */
typedef struct {
    char source_ip[16];
    char dest_ip[16];
    int port;
    char protocol[8];
    int size;
} Packet;

/* Define a threshold for suspicious data packets */
#define SUSPICIOUS_THRESHOLD 1024
#define MAX_PACKETS 100

/* Function prototypes */
void capture_packets(Packet packets[], int *count);
bool analyze_packet(Packet *packet);
void log_incident(Packet *packet);

int main() {
    Packet packets[MAX_PACKETS];
    int packet_count = 0;

    printf("Starting Intrusion Detection System...\n");

    capture_packets(packets, &packet_count);

    for (int i = 0; i < packet_count; i++) {
        if (analyze_packet(&packets[i])) {
            log_incident(&packets[i]);
        }
    }

    printf("Intrusion Detection System finished processing packets.\n");
    return 0;
}

/* Simulate packet capture by generating random packets */
void capture_packets(Packet packets[], int *count) {
    const char *ips[] = {
        "192.168.1.1", "192.168.1.2", "192.168.1.3",
        "192.168.1.4", "192.168.1.5", "192.168.1.6"
    };
    const char *protocols[] = {"TCP", "UDP", "ICMP"};
    
    srand(time(NULL));
    *count = rand() % (MAX_PACKETS + 1); // Random number of packets

    for (int i = 0; i < *count; i++) {
        strcpy(packets[i].source_ip, ips[rand() % 6]);
        strcpy(packets[i].dest_ip, ips[rand() % 6]);
        packets[i].port = rand() % 65535;
        strcpy(packets[i].protocol, protocols[rand() % 3]);
        packets[i].size = rand() % 2048; // Packet size between 0 and 2048 bytes
    }
    printf("Captured %d packets for analysis.\n", *count);
}

/* Analyze packets for suspicious behavior */
bool analyze_packet(Packet *packet) {
    if (packet->size > SUSPICIOUS_THRESHOLD) {
        printf("Suspicious packet detected from %s to %s with size %d bytes.\n",
                   packet->source_ip, packet->dest_ip, packet->size);
        return true;
    }
    return false;
}

/* Log the incident to a file */
void log_incident(Packet *packet) {
    FILE *logFile = fopen("intrusion_log.txt", "a");
    if (logFile == NULL) {
        perror("Failed to open log file");
        return;
    }
    fprintf(logFile, "Incident logged: Source: %s, Destination: %s, Port: %d, Protocol: %s, Size: %d bytes\n",
            packet->source_ip, packet->dest_ip, packet->port, packet->protocol, packet->size);
    fclose(logFile);
    printf("Logged incident from %s to %s\n", packet->source_ip, packet->dest_ip);
}