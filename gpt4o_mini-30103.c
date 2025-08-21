//GPT-4o-mini DATASET v1.0 Category: Network Ping Test ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/ip_icmp.h>
#include <errno.h>
#include <signal.h>

#define PACKET_SIZE 64
#define TIMEOUT 1
#define MAX_WAIT_TIME 5
#define ICMP_ECHO_REQUEST 8

struct packet {
    struct icmphdr header;
    char msg[PACKET_SIZE - sizeof(struct icmphdr)];
};

// Function to calculate checksum
unsigned short calculate_checksum(void *b, int len) {
    unsigned short *buf = b;
    unsigned int sum = 0;
    unsigned short result;

    for (sum = 0; len > 1; len -= 2)
        sum += *buf++;
    if (len == 1)
        sum += *(unsigned char *)buf;
    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += (sum >> 16);
    result = ~sum;
    return result;
}

// Function to send ICMP ping
int ping(const char *ip) {
    int sockfd;
    struct sockaddr_in addr;
    struct packet pckt;
    struct sockaddr_in r_addr;
    int addr_len = sizeof(r_addr);
    int num_sent = 0;
    int num_recv = 0;
    struct timeval tv_out;
    
    // Creating Raw Socket
    sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return -1;
    }

    // Setting timeout for socket
    tv_out.tv_sec = TIMEOUT;
    tv_out.tv_usec = 0;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv_out, sizeof(tv_out));

    // Setting up destination address
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(ip);

    // Preparing the packet
    memset(&pckt, 0, sizeof(pckt));
    pckt.header.type = ICMP_ECHO_REQUEST;
    pckt.header.un.echo.id = getpid();
    strcpy(pckt.msg, "Ping");
    pckt.header.un.echo.sequence = num_sent++;
    pckt.header.checksum = calculate_checksum(&pckt, sizeof(pckt));

    // Sending the packet
    if (sendto(sockfd, &pckt, sizeof(pckt), 0, (struct sockaddr*)&addr, sizeof(addr)) <= 0) {
        perror("Send Failed");
    } else {
        num_sent++;
    }

    // Receiving the reply
    if (recvfrom(sockfd, &pckt, sizeof(pckt), 0, (struct sockaddr*)&r_addr, &addr_len) > 0) {
        num_recv++;
        printf("Reply from %s: bytes=%lu time<%dms\n", ip, sizeof(pckt), TIMEOUT);
    } else {
        perror("No Response");
    }

    close(sockfd);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <IP-Address>\n", argv[0]);
        exit(1);
    }

    const char *ip_address = argv[1];
    printf("Pinging %s:\n", ip_address);

    for (int i = 0; i < 4; i++) {
        ping(ip_address);
        sleep(1);
    }

    printf("Ping test completed\n");
    return 0;
}