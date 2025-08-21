//GEMINI-pro DATASET v1.0 Category: Network Ping Test ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

// Define the maximum packet size
#define MAX_PACKET_SIZE 65536

// Ping statistics structure
typedef struct ping_stats {
    int sent;
    int received;
    int lost;
    double min_rtt;
    double max_rtt;
    double avg_rtt;
} ping_stats;

// Function to send a ping packet
void send_ping(int sockfd, struct sockaddr_in *addr, ping_stats *stats) {
    // Create the ping packet
    char packet[MAX_PACKET_SIZE];
    memset(packet, 0, sizeof(packet));
    packet[0] = 0x08;  // Echo request
    packet[1] = 0x00;  // No options
    packet[2] = 0x00;  // 16-bit checksum
    packet[3] = 0x00;  // Sequence number (0 for first packet)
    *(uint16_t *)(packet + 4) = htons(stats->sent);  // Identification number
    gettimeofday((struct timeval *)(packet + 8), NULL);  // Timestamp

    // Send the packet
    if (sendto(sockfd, packet, sizeof(packet), 0, (struct sockaddr *)addr, sizeof(*addr)) < 0) {
        perror("sendto");
        exit(1);
    }

    stats->sent++;
}

// Function to receive a ping reply
void receive_ping(int sockfd, struct sockaddr_in *addr, ping_stats *stats) {
    // Create a buffer for the reply packet
    char packet[MAX_PACKET_SIZE];
    memset(packet, 0, sizeof(packet));

    // Receive the reply packet
    struct sockaddr_in from_addr;
    socklen_t from_len = sizeof(from_addr);
    ssize_t nbytes = recvfrom(sockfd, packet, sizeof(packet), 0, (struct sockaddr *)&from_addr, &from_len);
    if (nbytes < 0) {
        perror("recvfrom");
        exit(1);
    }

    // Check if the reply packet is valid
    if (nbytes < sizeof(packet) || packet[0] != 0x08 || packet[1] != 0x00 || packet[2] != 0x00 || packet[3] != 0x00) {
        printf("Invalid ping reply packet\n");
        return;
    }

    // Update the ping statistics
    stats->received++;

    // Calculate the round-trip time (RTT)
    struct timeval *recv_time = (struct timeval *)(packet + 8);
    struct timeval *sent_time = (struct timeval *)(packet + 16);
    double rtt = (double)(recv_time->tv_sec - sent_time->tv_sec) * 1000.0 + (double)(recv_time->tv_usec - sent_time->tv_usec) / 1000.0;

    // Update the minimum, maximum, and average RTT
    if (stats->min_rtt == 0.0 || rtt < stats->min_rtt) {
        stats->min_rtt = rtt;
    }
    if (rtt > stats->max_rtt) {
        stats->max_rtt = rtt;
    }
    stats->avg_rtt = (stats->avg_rtt * (stats->received - 1) + rtt) / stats->received;
}

// Function to print the ping statistics
void print_ping_stats(ping_stats *stats) {
    printf("Ping statistics for %d packets:\n", stats->sent);
    printf("  Packets sent: %d\n", stats->sent);
    printf("  Packets received: %d\n", stats->received);
    printf("  Packets lost: %d\n", stats->lost);
    printf("  Minimum RTT: %.3f ms\n", stats->min_rtt);
    printf("  Maximum RTT: %.3f ms\n", stats->max_rtt);
    printf("  Average RTT: %.3f ms\n", stats->avg_rtt);
}

int main(int argc, char **argv) {
    // Check if the user provided a hostname or IP address
    if (argc < 2) {
        printf("Usage: %s <hostname or IP address>\n", argv[0]);
        exit(1);
    }

    // Create a socket for sending and receiving ping packets
    int sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // Set the socket options
    int on = 1;
    if (setsockopt(sockfd, SOL_IP, IP_HDRINCL, &on, sizeof(on)) < 0) {
        perror("setsockopt");
        exit(1);
    }

    // Get the destination address
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(0);  // Use an ephemeral port
    if (inet_pton(AF_INET, argv[1], &addr.sin_addr) < 0) {
        perror("inet_pton");
        exit(1);
    }

    // Create a ping statistics structure
    ping_stats stats;
    memset(&stats, 0, sizeof(stats));

    // Send ping packets and receive replies
    int num_packets = 10;
    for (int i = 0; i < num_packets; i++) {
        send_ping(sockfd, &addr, &stats);
        receive_ping(sockfd, &addr, &stats);
    }

    // Print the ping statistics
    print_ping_stats(&stats);

    // Close the socket
    close(sockfd);

    return 0;
}