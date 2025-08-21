//GPT-4o-mini DATASET v1.0 Category: Network Ping Test ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <errno.h>

#define PACKET_SIZE 64
#define PING_COUNT 4

struct ping_packet {
    struct sockaddr_in addr;
    char msg[PACKET_SIZE];
};

void reveal_packet(struct ping_packet *pkt) {
    printf("PING %s: %s\n", inet_ntoa(pkt->addr.sin_addr), pkt->msg);
}

int create_socket() {
    int sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sockfd == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

void (*ping_callback)(struct ping_packet*) = reveal_packet;

void send_ping(int sockfd, struct sockaddr_in *addr) {
    struct ping_packet pkt;
    pkt.addr = *addr;
    snprintf(pkt.msg, sizeof(pkt.msg), "Hello from the ping test!");

    int bytes_sent = sendto(sockfd, &pkt, sizeof(pkt), 0, (struct sockaddr *) addr, sizeof(*addr));
    
    if (bytes_sent < 0) {
        perror("Ping send failed");
    } else {
        ping_callback(&pkt);
    }
}

void receive_ping(int sockfd) {
    struct ping_packet recv_pkt;
    struct sockaddr_in sender_addr;
    socklen_t addr_len = sizeof(sender_addr);
    
    while (1) {
        int bytes_received = recvfrom(sockfd, &recv_pkt, sizeof(recv_pkt), 0, (struct sockaddr *)&sender_addr, &addr_len);
        if (bytes_received < 0) {
            perror("Failed to receive ping");
            break;
        } else {
            printf("Received from %s: %s\n", inet_ntoa(sender_addr.sin_addr), recv_pkt.msg);
        }
    }
}

void ping(const char *ip_address) {
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(0);
    inet_pton(AF_INET, ip_address, &addr.sin_addr);

    int sockfd = create_socket();
    
    for (int i = 0; i < PING_COUNT; i++) {
        send_ping(sockfd, &addr);
        sleep(1); // hold for a while before sending the next ping
    }

    receive_ping(sockfd);
    close(sockfd);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP Address>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    printf("Starting ping test to %s...\n", argv[1]);
    ping(argv[1]);
    
    return EXIT_SUCCESS;
}