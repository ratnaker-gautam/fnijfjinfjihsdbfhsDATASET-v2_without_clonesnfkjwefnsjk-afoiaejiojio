//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <errno.h>
#include <time.h>

#define MAX_SERVERS 10
#define PACKET_SIZE 64
#define TIMEOUT 1

struct server {
    char ip[16];
    int port;
    double latency;
    int packet_loss;
};

struct server servers[MAX_SERVERS];
int server_count = 0;

void add_server(const char *ip, int port) {
    if (server_count < MAX_SERVERS) {
        strcpy(servers[server_count].ip, ip);
        servers[server_count].port = port;
        servers[server_count].latency = 0;
        servers[server_count].packet_loss = 0;
        server_count++;
    } else {
        printf("Max server limit reached.\n");
    }
}

double ping_server(const char *ip, int port) {
    int sockfd;
    struct sockaddr_in server_addr;
    struct timespec start, end;
    char buffer[PACKET_SIZE];

    sockfd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return -1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, ip, &server_addr.sin_addr);

    clock_gettime(CLOCK_MONOTONIC, &start);
    if (sendto(sockfd, buffer, PACKET_SIZE, 0, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Send failed");
        close(sockfd);
        return -1;
    }

    fd_set readfds;
    struct timeval timeout;
    timeout.tv_sec = TIMEOUT;
    timeout.tv_usec = 0;

    FD_ZERO(&readfds);
    FD_SET(sockfd, &readfds);

    if (select(sockfd + 1, &readfds, NULL, NULL, &timeout) > 0) {
        clock_gettime(CLOCK_MONOTONIC, &end);
        close(sockfd);

        double latency = (end.tv_sec - start.tv_sec) * 1e3 + (end.tv_nsec - start.tv_nsec) / 1e6;
        return latency;
    } else {
        close(sockfd);
        return -1; // Packet loss
    }
}

void monitor_qos() {
    printf("Cyberpunk QoS Monitor - Checking server quality...\n");
    printf("---------------------------------------------------\n");
    for (int i = 0; i < server_count; i++) {
        double latency = ping_server(servers[i].ip, servers[i].port);
        if (latency >= 0) {
            servers[i].latency = latency;
            servers[i].packet_loss = 0; // We received a response
        } else {
            servers[i].packet_loss++;
            servers[i].latency = -1; // Indicate a packet loss
        }
        
        printf("Server: %s:%d | ", servers[i].ip, servers[i].port);
        if (servers[i].latency >= 0) {
            printf("Latency: %.2f ms | Packet Loss: %d\n", servers[i].latency, servers[i].packet_loss);
        } else {
            printf("Packet Loss detected | Total Losses: %d\n", servers[i].packet_loss);
        }
    }
    printf("---------------------------------------------------\n");
}

int main() {
    // Add your servers here
    add_server("192.168.1.1", 8080);
    add_server("192.168.1.2", 8080);
    add_server("10.0.0.1", 8000);
    add_server("172.16.0.1", 8080);
    
    while (1) {
        monitor_qos();
        sleep(5); // Wait for 5 seconds before the next check
    }

    return 0;
}