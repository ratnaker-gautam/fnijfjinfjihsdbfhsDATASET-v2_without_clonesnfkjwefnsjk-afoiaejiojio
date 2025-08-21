//GPT-4o-mini DATASET v1.0 Category: Network Ping Test ; Style: Sherlock Holmes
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
#include <signal.h>
#include <time.h>

#define PACKET_SIZE 64
#define PING_COUNT 4

// Struct to hold the ping packet information resembling Watson's notes.
struct ping_packet {
    struct icmphdr hdr;
    char msg[PACKET_SIZE - sizeof(struct icmphdr)];
};

// Function to calculate the checksum for the ping packet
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

// This magical function sends the ping request to the target address.
void send_ping(int sockfd, struct sockaddr_in *addr, int ping_no) {
    struct ping_packet packet;
    struct sockaddr_in r_addr;
    socklen_t addr_len = sizeof(r_addr);
    int send_status;

    memset(&packet, 0, sizeof(packet));
    packet.hdr.type = ICMP_ECHO;
    packet.hdr.un.echo.id = getpid();
    packet.hdr.un.echo.sequence = ping_no;
    strcpy(packet.msg, "Elementary, my dear Watson!");

    packet.hdr.checksum = checksum(&packet, sizeof(packet));

    send_status = sendto(sockfd, &packet, sizeof(packet), 0, (struct sockaddr *)addr, sizeof(*addr));
    if (send_status < 0) {
        perror("Failed to send ping");
        exit(EXIT_FAILURE);
    }
}

// The majestic function that awaits the reply from the network.
void receive_ping(int sockfd) {
    struct ping_packet packet;
    struct sockaddr_in r_addr;
    socklen_t addr_len = sizeof(r_addr);
    ssize_t recv_status = recvfrom(sockfd, &packet, sizeof(packet), 0, (struct sockaddr *)&r_addr, &addr_len);

    if (recv_status < 0) {
        perror("Failed to receive ping");
        exit(EXIT_FAILURE);
    }

    // Parse the received packet to extract some pertinent details
    printf("Received ping from %s: seq=%u\n",
            inet_ntoa(r_addr.sin_addr),
            packet.hdr.un.echo.sequence);
}

// The great orchestrator of our ping testing, where the adventure begins.
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP Address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int sockfd;
    struct sockaddr_in addr;

    // Creating socket file descriptor
    if ((sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(argv[1]);

    printf("Sherlock Holmes: Ah, let us commence the ping examination of %s...\n", argv[1]);

    for (int i = 0; i < PING_COUNT; ++i) {
        // Send the ping packet
        send_ping(sockfd, &addr, i + 1);
        // Allow time for the target to respond
        sleep(1);
        // Listen for the reply
        receive_ping(sockfd);
    }

    printf("Holmes: The ping investigation is complete.\n");
    
    close(sockfd);
    return EXIT_SUCCESS;
}