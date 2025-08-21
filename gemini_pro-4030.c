//GEMINI-pro DATASET v1.0 Category: Network Ping Test ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_PACKET_SIZE 65535
#define ICMP_ECHO_REQUEST 8
#define ICMP_ECHO_REPLY 0
#define ICMP_TIME_EXCEEDED 11
#define ICMP_DEST_UNREACHABLE 3
#define ICMP_HEADER_SIZE 8

struct icmp_header {
    uint8_t type;
    uint8_t code;
    uint16_t checksum;
    uint16_t identifier;
    uint16_t sequence_number;
    uint32_t timestamp;
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <hostname or IP address>\n", argv[0]);
        return 1;
    }

    // Create a raw socket
    int sock = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    // Set socket options
    int optval = 1;
    if (setsockopt(sock, IPPROTO_IP, IP_HDRINCL, &optval, sizeof(optval)) < 0) {
        perror("setsockopt");
        return 1;
    }

    // Get the destination IP address
    struct sockaddr_in dest_addr;
    memset(&dest_addr, 0, sizeof(dest_addr));
    dest_addr.sin_family = AF_INET;
    if (inet_pton(AF_INET, argv[1], &dest_addr.sin_addr) != 1) {
        perror("inet_pton");
        return 1;
    }

    // Create an ICMP echo request packet
    struct icmp_header icmp_request;
    memset(&icmp_request, 0, sizeof(icmp_request));
    icmp_request.type = ICMP_ECHO_REQUEST;
    icmp_request.code = 0;
    icmp_request.identifier = getpid();
    icmp_request.sequence_number = 0;
    icmp_request.timestamp = htonl(time(NULL));

    // Calculate the ICMP checksum
    unsigned short checksum = 0;
    unsigned short* data = (unsigned short*)&icmp_request;
    for (int i = 0; i < ICMP_HEADER_SIZE/2; i++) {
        checksum += *data++;
    }
    checksum = (checksum & 0xFFFF) + (checksum >> 16);
    checksum ^= 0xFFFF;
    icmp_request.checksum = htons(checksum);

    // Send the ICMP echo request packet
    if (sendto(sock, &icmp_request, ICMP_HEADER_SIZE, 0, (struct sockaddr*)&dest_addr, sizeof(dest_addr)) < 0) {
        perror("sendto");
        return 1;
    }

    // Receive the ICMP echo reply packet
    struct sockaddr_in source_addr;
    socklen_t source_addr_len = sizeof(source_addr);
    char packet[MAX_PACKET_SIZE];
    memset(packet, 0, sizeof(packet));
    int recv_len = recvfrom(sock, packet, sizeof(packet), 0, (struct sockaddr*)&source_addr, &source_addr_len);
    if (recv_len < 0) {
        perror("recvfrom");
        return 1;
    }

    // Process the ICMP echo reply packet
    struct icmp_header* icmp_reply = (struct icmp_header*)packet;
    if (icmp_reply->type != ICMP_ECHO_REPLY) {
        printf("Received ICMP packet with type %d, expected type %d\n", icmp_reply->type, ICMP_ECHO_REPLY);
        return 1;
    }

    // Calculate the elapsed time
    uint32_t elapsed_time = ntohl(icmp_reply->timestamp) - ntohl(icmp_request.timestamp);
    printf("Elapsed time: %u ms\n", elapsed_time);

    // Close the socket
    close(sock);

    return 0;
}