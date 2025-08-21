//GPT-4o-mini DATASET v1.0 Category: Network Ping Test ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/ip_icmp.h>
#include <netinet/in.h>
#include <errno.h>
#include <time.h>
#include <signal.h>

#define PACKET_SIZE 64
#define TIMEOUT 1
#define MAX_ATTEMPTS 4

struct ping_packet {
    struct icmphdr hdr;
    char msg[PACKET_SIZE - sizeof(struct icmphdr)];
};

// Function for calculating checksum
unsigned short checksum(void *b, int len) {
    unsigned short *buf = b;
    unsigned int sum = 0;
    unsigned short result;

    for (sum = 0; len > 1; len -= 2) {
        sum += *buf++;
    }
    if (len == 1) {
        sum += *(unsigned char *)buf;
    }
    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += (sum >> 16);
    result = ~sum;
    return result;
}

// Function for pinging a host
void ping(const char *host) {
    int sockfd;
    struct sockaddr_in addr;
    struct ping_packet packet;
    struct timeval tv_out;
    
    // Create a raw socket
    if ((sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    // Setting timeout
    tv_out.tv_sec = TIMEOUT;
    tv_out.tv_usec = 0;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tv_out, sizeof tv_out);

    // Prepare address struct
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(0);
    addr.sin_addr.s_addr = inet_addr(host);

    // Initialize packet
    memset(&packet, 0, sizeof(packet));
    packet.hdr.type = ICMP_ECHO;
    packet.hdr.un.echo.id = getpid();
    strcpy(packet.msg, "Ping Test!");
    packet.hdr.un.echo.sequence = 1;
    packet.hdr.checksum = checksum(&packet, sizeof(packet));

    printf("Pinging %s:\n", host);

    // Send packets
    for (int i = 0; i < MAX_ATTEMPTS; i++) {
        if (sendto(sockfd, &packet, sizeof(packet), 0, (struct sockaddr*)&addr, sizeof(addr)) <= 0) {
            perror("Sendto failed");
            continue;
        }

        // Receive response
        socklen_t len = sizeof(addr);
        if (recvfrom(sockfd, &packet, sizeof(packet), 0, (struct sockaddr*)&addr, &len) <= 0) {
            printf("Ping %d: Timeout\n", i + 1);
            continue;
        }

        // Check response
        if (packet.hdr.type == ICMP_ECHOREPLY && packet.hdr.un.echo.id == getpid()) {
            printf("Ping %d: Received from %s: bytes=%d time<%ld ms\n", 
                   i + 1, host, PACKET_SIZE, TIMEOUT * 1000);
        } else {
            printf("Ping %d: Response from unknown source.\n", i + 1);
        }
        
        sleep(1);
    }

    close(sockfd);
    printf("Ping test completed!\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <IP Address or Hostname>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    ping(argv[1]);

    return EXIT_SUCCESS;
}