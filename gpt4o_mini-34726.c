//GPT-4o-mini DATASET v1.0 Category: Network Ping Test ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/ip_icmp.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <signal.h>
#include <time.h>

#define PACKET_SIZE     64
#define PING_COUNT      4

struct ping_packet {
    struct icmphdr hdr;
    char msg[PACKET_SIZE - sizeof(struct icmphdr)];
};

void handle_response(int sockfd, struct sockaddr_in *addr) {
    struct ping_packet packet;
    socklen_t addr_len = sizeof(*addr);
    int nbytes = recvfrom(sockfd, &packet, sizeof(packet), 0, (struct sockaddr *) addr, &addr_len);
    
    if (nbytes < 0) {
        perror("Failed to receive packet");
        return;
    }
    
    if (packet.hdr.type == ICMP_ECHOREPLY) {
        printf("🥳 Received reply from %s: time=%.2f ms\n", inet_ntoa(addr->sin_addr), (double) packet.hdr.un.echo.sequence);
    }
}

void ping(const char *ip_address) {
    struct sockaddr_in addr;
    struct ping_packet packet;
    int sockfd;
    
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(ip_address);

    if ((sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < PING_COUNT; i++) {
        memset(&packet, 0, sizeof(packet));
        packet.hdr.type = ICMP_ECHO;
        packet.hdr.un.echo.id = getpid();
        packet.hdr.un.echo.sequence = i + 1;
        packet.hdr.checksum = htons(packet.hdr.type + packet.hdr.un.echo.id + packet.hdr.un.echo.sequence);
        strcpy(packet.msg, "🌟 Ping Test!");

        printf("🚀 Pinging %s... ", ip_address);
        
        if (sendto(sockfd, &packet, sizeof(packet), 0, (struct sockaddr *)&addr, sizeof(addr)) <= 0) {
            perror("Sending packet failed");
        }
        
        handle_response(sockfd, &addr);
        usleep(1000000);  // Sleep for 1 second
    }

    close(sockfd);
    printf("🎉 Finished ping tests!\n");
}

int main() {
    char ip_address[16];

    printf("🌞 Welcome to the Happy Ping Tester! 🌞\n");
    printf("Please enter an IP address to ping: ");
    scanf("%15s", ip_address);
    
    printf("🔍 Pinging %s...\n", ip_address);
    ping(ip_address);
    
    printf("✨ Thanks for using the Happy Ping Tester! Goodbye! ✨\n");
    return 0;
}