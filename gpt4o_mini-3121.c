//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <net/ethernet.h>
#include <netpacket/packet.h>
#include <time.h>

#define BUFFER_SIZE 2048

void get_timestamp(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
}

void log_qos_event(const char *event) {
    char timestamp[20];
    get_timestamp(timestamp, sizeof(timestamp));
    printf("[%s] %s\n", timestamp, event);
}

int create_socket() {
    int sockfd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (sockfd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

void monitor_traffic(int sockfd) {
    unsigned char buffer[BUFFER_SIZE];
    struct sockaddr saddr;
    int saddr_len = sizeof(saddr);

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int data_size = recvfrom(sockfd, buffer, BUFFER_SIZE, 0, &saddr, (socklen_t *)&saddr_len);
        if (data_size < 0) {
            perror("Error receiving packet");
            continue;
        }

        struct ethhdr *eth = (struct ethhdr *)buffer;
        if (ntohs(eth->h_proto) == ETH_P_IP) {
            struct iphdr *ip = (struct iphdr *)(buffer + sizeof(struct ethhdr));
            log_qos_event("IP Packet received");

            printf("Packet details:\n");
            printf("Source IP: %u.%u.%u.%u\n",
                   (ip->saddr & 0xFF), (ip->saddr >> 8) & 0xFF,
                   (ip->saddr >> 16) & 0xFF, (ip->saddr >> 24) & 0xFF);
            printf("Destination IP: %u.%u.%u.%u\n",
                   (ip->daddr & 0xFF), (ip->daddr >> 8) & 0xFF,
                   (ip->daddr >> 16) & 0xFF, (ip->daddr >> 24) & 0xFF);
        }
        usleep(100000); // Adding a small delay for QoS
    }
}

int main() {
    int sockfd = create_socket();
    log_qos_event("Starting network QoS monitoring...");

    monitor_traffic(sockfd);

    close(sockfd);
    return 0;
}