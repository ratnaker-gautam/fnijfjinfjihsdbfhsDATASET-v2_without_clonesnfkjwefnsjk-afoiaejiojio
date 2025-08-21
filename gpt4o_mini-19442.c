//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_RULES 10
#define MAX_IP_LENGTH 16
#define MAX_LOG_LENGTH 256

typedef struct {
    char ip[MAX_IP_LENGTH];
    int alertLevel;
} Rule;

typedef struct {
    char ip[MAX_IP_LENGTH];
    time_t timestamp;
} Packet;

Rule rules[MAX_RULES];
int ruleCount = 0;

void loadRules() {
    strcpy(rules[0].ip, "192.168.1.10");
    rules[0].alertLevel = 5;

    strcpy(rules[1].ip, "10.0.0.255");
    rules[1].alertLevel = 8;

    strcpy(rules[2].ip, "172.16.0.1");
    rules[2].alertLevel = 7;

    strcpy(rules[3].ip, "192.168.1.5");
    rules[3].alertLevel = 3;

    ruleCount = 4; // Total number of rules loaded
}

int checkPacket(const Packet* packet) {
    for (int i = 0; i < ruleCount; i++) {
        if (strcmp(packet->ip, rules[i].ip) == 0) {
            return rules[i].alertLevel;
        }
    }
    return 0; // No alert
}

void logAlert(const Packet* packet, int alertLevel) {
    FILE* logFile = fopen("intrusion_log.txt", "a");
    if (logFile == NULL) {
        perror("Unable to open log file");
        return;
    }

    char buffer[MAX_LOG_LENGTH];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime(&packet->timestamp));
    fprintf(logFile, "[%s] ALERT! IP: %s, Alert Level: %d\n", buffer, packet->ip, alertLevel);
    fclose(logFile);
}

void simulatePacketCapture() {
    const char* testIPs[] = {
        "192.168.1.10", 
        "10.0.0.1", 
        "172.16.0.1", 
        "192.168.1.5", 
        "192.168.1.20"
    };

    for (int i = 0; i < 5; i++) {
        Packet packet;
        strcpy(packet.ip, testIPs[i]);
        packet.timestamp = time(NULL);

        printf("Captured packet from %s...\n", packet.ip);
        
        int alertLevel = checkPacket(&packet);
        if (alertLevel > 0) {
            printf("Intrusion detected! Alert Level: %d\n", alertLevel);
            logAlert(&packet, alertLevel);
        } else {
            printf("No threats detected from %s.\n", packet.ip);
        }

        // Simulate delay between packet captures
        sleep(1);
    }
}

int main() {
    printf("Welcome to the Intrusion Detection System!\n");
    printf("Loading rules...\n");
    loadRules();
    
    printf("Rules successfully loaded! Ready to capture packets...\n");

    // Simulating packet capture
    simulatePacketCapture();

    printf("Packet capture simulation completed. Check 'intrusion_log.txt' for alerts!\n");
    return 0;
}