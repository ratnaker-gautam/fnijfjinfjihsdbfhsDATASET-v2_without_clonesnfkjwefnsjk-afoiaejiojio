//GEMINI-pro DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUF_SIZE 1024

// QoS parameters
#define QOS_PRIO 6
#define QOS_FLOW 1

// Recursive function to monitor QoS
int monitor_qos(int sockfd, struct sockaddr_in addr, socklen_t addrlen) {
    // Receive data from client
    char buf[BUF_SIZE];
    int recv_size = recvfrom(sockfd, buf, BUF_SIZE, 0, (struct sockaddr*)&addr, &addrlen);
    if (recv_size < 0) {
        perror("recvfrom");
        return -1;
    }

    // Parse QoS parameters from received data
    int prio = buf[0];
    int flow = buf[1];

    // Check if QoS parameters match expected values
    if (prio != QOS_PRIO || flow != QOS_FLOW) {
        printf("QoS parameters do not match expected values: prio=%d, flow=%d\n", prio, flow);
        return -1;
    }

    // Print received data
    printf("Received data: %s\n", buf + 2);

    // Recursively call monitor_qos() to continue monitoring QoS
    return monitor_qos(sockfd, addr, addrlen);
}

int main() {
    // Create a UDP socket
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }

    // Set QoS parameters for the socket
    int qos_prio = QOS_PRIO;
    setsockopt(sockfd, SOL_IP, IP_TOS, &qos_prio, sizeof(qos_prio));
    int qos_flow = QOS_FLOW;
    setsockopt(sockfd, IPPROTO_IP, IP_TOS, &qos_flow, sizeof(qos_flow));

    // Bind the socket to the port
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return -1;
    }

    // Monitor QoS
    socklen_t addrlen = sizeof(addr);
    monitor_qos(sockfd, addr, addrlen);

    // Close the socket
    close(sockfd);

    return 0;
}