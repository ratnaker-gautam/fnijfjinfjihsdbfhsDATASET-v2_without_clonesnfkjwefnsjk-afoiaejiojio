//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <time.h>

#define MAX_SERVERS 10
#define SERVER_ADDRESS "8.8.8.8" // Example: Google's DNS server
#define PORT 53
#define MONITOR_INTERVAL 5 // In seconds
#define TIMEOUT 2 // In seconds

typedef struct {
    char address[INET_ADDRSTRLEN];
    int packetsSent;
    int packetsReceived;
    double latencySum;
    double averageLatency;
    int isActive;
} QosMonitor;

void initializeMonitor(QosMonitor *monitor, const char *address) {
    strncpy(monitor->address, address, INET_ADDRSTRLEN);
    monitor->packetsSent = 0;
    monitor->packetsReceived = 0;
    monitor->latencySum = 0.0;
    monitor->averageLatency = 0.0;
    monitor->isActive = 1;
}

double getCurrentTimeInSeconds() {
    return (double)clock() / CLOCKS_PER_SEC;
}

void printMonitorReport(QosMonitor *monitor) {
    printf("Monitor Report for %s:\n", monitor->address);
    printf("Packets Sent: %d\n", monitor->packetsSent);
    printf("Packets Received: %d\n", monitor->packetsReceived);
    if (monitor->packetsReceived > 0) {
        monitor->averageLatency = monitor->latencySum / monitor->packetsReceived;
        printf("Average Latency: %.2f ms\n", monitor->averageLatency * 1000);
    } else {
        printf("No packets received. Latency N/A.\n");
    }
    printf("-------------------------------------------------\n");
}

int pingServer(QosMonitor *monitor) {
    int sockfd;
    struct sockaddr_in serverAddr;
    char buffer[64];
    struct timespec start, end;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return -1;
    }

    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    inet_pton(AF_INET, monitor->address, &serverAddr.sin_addr);

    strcpy(buffer, "Ping"); // Just a placeholder message for ping
    clock_gettime(CLOCK_MONOTONIC, &start);
    
    sendto(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    monitor->packetsSent++;

    fd_set readfds;
    struct timeval timeout;
    timeout.tv_sec = TIMEOUT;
    timeout.tv_usec = 0;

    FD_ZERO(&readfds);
    FD_SET(sockfd, &readfds);

    int activity = select(sockfd + 1, &readfds, NULL, NULL, &timeout);
    clock_gettime(CLOCK_MONOTONIC, &end);

    double latency = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9; // in seconds
    monitor->latencySum += latency;

    if (activity > 0) {
        monitor->packetsReceived++;
        close(sockfd);
        return 0; // Successful ping
    }

    close(sockfd);
    return -1; // Ping failed
}

void monitorQualityOfService(QosMonitor *monitor) {
    while (monitor->isActive) {
        int result = pingServer(monitor);
        if (result == 0) {
            printf("Ping to %s successful!\n", monitor->address);
        } else {
            printf("Ping to %s failed!\n", monitor->address);
        }

        printMonitorReport(monitor);
        sleep(MONITOR_INTERVAL);
    }
}

int main(int argc, char *argv[]) {
    QosMonitor monitors[MAX_SERVERS];
    int monitorCount = 1;

    printf("Starting QoS Monitor for network...\n");
    initializeMonitor(&monitors[0], SERVER_ADDRESS);

    monitorQualityOfService(&monitors[0]);

    return 0;
}