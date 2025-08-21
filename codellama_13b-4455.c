//Code Llama-13B DATASET v1.0 Category: Network Ping Test ; Style: high level of detail
// ping_test.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <netdb.h>

#define BUF_SIZE 1024
#define PING_COUNT 3

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <host>\n", argv[0]);
        return 1;
    }

    // Create a socket for the ping test
    int sock = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sock == -1) {
        perror("socket");
        return 1;
    }

    // Set the IP header TTL to 64
    int ttl = 64;
    if (setsockopt(sock, IPPROTO_IP, IP_TTL, &ttl, sizeof(ttl)) == -1) {
        perror("setsockopt");
        return 1;
    }

    // Set the ICMP request packet type to 8 (echo request)
    struct icmp_packet {
        uint8_t type;
        uint8_t code;
        uint16_t checksum;
        uint16_t id;
        uint16_t seq;
        uint8_t data[12];
    } ping_request;
    ping_request.type = 8;
    ping_request.code = 0;
    ping_request.checksum = 0;
    ping_request.id = htons(getpid());
    ping_request.seq = htons(1);

    // Send the ICMP request packet
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = inet_addr(argv[1]);
    if (sendto(sock, &ping_request, sizeof(ping_request), 0, (struct sockaddr *)&address, sizeof(address)) == -1) {
        perror("sendto");
        return 1;
    }

    // Receive the ICMP response packet
    struct sockaddr_in response_address;
    socklen_t response_address_len = sizeof(response_address);
    struct icmp_packet response_packet;
    if (recvfrom(sock, &response_packet, sizeof(response_packet), 0, (struct sockaddr *)&response_address, &response_address_len) == -1) {
        perror("recvfrom");
        return 1;
    }

    // Check if the response packet is an ICMP echo reply
    if (response_packet.type != 0) {
        printf("Received an ICMP %d packet instead of an echo reply\n", response_packet.type);
        return 1;
    }

    // Check if the response packet has the correct ID and sequence number
    if (response_packet.id != ping_request.id || response_packet.seq != ping_request.seq) {
        printf("Received an ICMP echo reply with incorrect ID (%d) or sequence number (%d)\n", response_packet.id, response_packet.seq);
        return 1;
    }

    // Print the IP address and round-trip time of the response packet
    char ip_address[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &response_address.sin_addr, ip_address, sizeof(ip_address));
    printf("IP address: %s\n", ip_address);
    printf("Round-trip time: %f ms\n", (double)response_packet.checksum / 1000);

    return 0;
}