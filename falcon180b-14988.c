//Falcon-180B DATASET v1.0 Category: Firewall ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define PORT 8080
#define IP "127.0.0.1"

char buffer[BUFFER_SIZE];

void process_packet(char* packet, int packet_size) {
    struct iphdr* ip_header = (struct iphdr*)packet;
    struct tcphdr* tcp_header = (struct tcphdr*)(packet + ip_header->ihl * 4);

    if(ip_header->protocol == IPPROTO_TCP && tcp_header->dest == htons(PORT)) {
        char* payload = (char*)(packet + ip_header->ihl * 4 + tcp_header->doff * 4);
        int payload_size = packet_size - ip_header->ihl * 4 - tcp_header->doff * 4;

        strncpy(buffer, payload, payload_size);
        buffer[payload_size] = '\0';

        printf("Received packet: %s\n", buffer);
    }
}

int main() {
    int sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);

    if(sockfd == -1) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(IP);
    server_addr.sin_port = htons(PORT);

    if(bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    while(1) {
        memset(buffer, 0, BUFFER_SIZE);
        int packet_size = recvfrom(sockfd, buffer, BUFFER_SIZE, 0, NULL, NULL);

        if(packet_size <= 0) {
            printf("No packet received\n");
            continue;
        }

        process_packet(buffer, packet_size);
    }

    close(sockfd);

    return 0;
}