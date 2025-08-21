//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PACKET_SIZE 1024
#define PORT 8080
#define DATA_INTERVAL 5

struct QoSStats {
    int totalPacketsReceived;
    int totalPacketsLost;
    double avgLatency;
};

void monitorQoS(int sockfd, struct QoSStats *stats, int count);
void printQoSStats(struct QoSStats stats);

double simulateLatency() {
    return (double)(rand() % 100) / 100; // Simulating latency between 0-0.99 seconds
}

int simulatePacketLoss() {
    return rand() % 10 < 1; // 10% chance of packet loss
}

void monitorQoS(int sockfd, struct QoSStats *stats, int count) {
    char buffer[MAX_PACKET_SIZE];
    struct sockaddr_in serverAddr;
    socklen_t addrLen = sizeof(serverAddr);
    
    int bytesReceived = recvfrom(sockfd, buffer, MAX_PACKET_SIZE, 0, (struct sockaddr*)&serverAddr, &addrLen);
    
    if (bytesReceived < 0) {
        perror("Receive error");
        return;
    }

    stats->totalPacketsReceived++;
    
    if (simulatePacketLoss()) {
        stats->totalPacketsLost++;
        printf("Packet lost!\n");
    } else {
        double latency = simulateLatency();
        stats->avgLatency = ((stats->avgLatency * count) + latency) / (count + 1);
        printf("Packet received: Latency = %.2f seconds\n", latency);
    }

    sleep(DATA_INTERVAL);
    monitorQoS(sockfd, stats, count + 1);
}

void printQoSStats(struct QoSStats stats) {
    printf("\n--- QoS Statistics ---\n");
    printf("Total Packets Received: %d\n", stats.totalPacketsReceived);
    printf("Total Packets Lost: %d\n", stats.totalPacketsLost);
    printf("Average Latency: %.2f seconds\n", stats.avgLatency);
}

int main() {
    srand(time(NULL));
    struct QoSStats stats = {0, 0, 0.0};

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return 1;
    }

    struct sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);

    if (bind(sockfd, (const struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("Bind failed");
        close(sockfd);
        return 1;
    }

    printf("Listening for packets on port %d...\n", PORT);
    monitorQoS(sockfd, &stats, 0);
    
    printQoSStats(stats);

    close(sockfd);
    return 0;
}