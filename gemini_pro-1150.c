//GEMINI-pro DATASET v1.0 Category: Network Ping Test ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

// Custom macros and data structures
#define MAX_PACKET_SIZE 64
#define ICMP_ECHO_REQUEST 8
#define ICMP_ECHO_REPLY 0
#define ICMP_HEADER_SIZE 8

typedef struct {
    uint8_t type;
    uint8_t code;
    uint16_t checksum;
    uint16_t id;
    uint16_t seq;
    char data[MAX_PACKET_SIZE - ICMP_HEADER_SIZE];
} icmp_packet;

// Function to calculate the checksum
uint16_t checksum(uint16_t *addr, int len) {
    uint32_t sum = 0;
    while (len > 1) {
        sum += *addr++;
        len -= 2;
    }
    if (len > 0) {
        sum += *(uint8_t *) addr;
    }
    while (sum >> 16) {
        sum = (sum & 0xffff) + (sum >> 16);
    }
    return ~sum;
}

// Function to receive the ICMP reply
int receive_icmp_reply(int sockfd, struct sockaddr_in *addr, socklen_t addrlen, char *buf, int buflen) {
    struct sockaddr_in from_addr;
    socklen_t from_addrlen = sizeof(from_addr);
    int nbytes;

    nbytes = recvfrom(sockfd, buf, buflen, 0, (struct sockaddr *) &from_addr, &from_addrlen);
    if (nbytes < 0) {
        perror("recvfrom");
        return -1;
    }

    if (from_addr.sin_addr.s_addr != addr->sin_addr.s_addr) {
        printf("Received from unexpected address\n");
        return -1;
    }

    return nbytes;
}

// Ping test function
int ping_test(char *hostname, int count, int timeout) {
    int sockfd;
    struct sockaddr_in addr;
    struct hostent *host;
    icmp_packet packet;
    char buf[MAX_PACKET_SIZE];
    int nbytes, i, seq;
    struct timeval tv;
    fd_set readfds;

    // Resolve the hostname
    host = gethostbyname(hostname);
    if (host == NULL) {
        printf("Unable to resolve %s\n", hostname);
        return -1;
    }

    // Create the socket
    sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }

    // Set the socket options
    tv.tv_sec = timeout / 1000;
    tv.tv_usec = (timeout % 1000) * 1000;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    // Set the destination address
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(inet_ntoa(*(struct in_addr *) host->h_addr_list[0]));
    addr.sin_port = 0;

    // Initialize the ICMP packet
    packet.type = ICMP_ECHO_REQUEST;
    packet.code = 0;
    packet.checksum = 0;
    packet.id = getpid();

    // Send the ICMP packet
    for (i = 0; i < count; i++) {
        packet.seq = seq++;
        packet.checksum = checksum((uint16_t *) &packet, sizeof(packet));
        nbytes = sendto(sockfd, &packet, sizeof(packet), 0, (struct sockaddr *) &addr, sizeof(addr));
        if (nbytes < 0) {
            perror("sendto");
            return -1;
        }

        // Wait for the ICMP reply
        FD_ZERO(&readfds);
        FD_SET(sockfd, &readfds);
        if (select(sockfd + 1, &readfds, NULL, NULL, &tv) < 0) {
            perror("select");
            return -1;
        }

        if (FD_ISSET(sockfd, &readfds)) {
            nbytes = receive_icmp_reply(sockfd, &addr, sizeof(addr), buf, sizeof(buf));
            if (nbytes < 0) {
                return -1;
            }

            // Check the ICMP reply
            if (buf[ICMP_HEADER_SIZE] != packet.type) {
                printf("Received unexpected ICMP type: %d\n", buf[ICMP_HEADER_SIZE]);
                continue;
            }
            if (buf[ICMP_HEADER_SIZE + 1] != packet.code) {
                printf("Received unexpected ICMP code: %d\n", buf[ICMP_HEADER_SIZE + 1]);
                continue;
            }
            if (buf[ICMP_HEADER_SIZE + 2] != packet.id) {
                printf("Received unexpected ICMP id: %d\n", buf[ICMP_HEADER_SIZE + 2]);
                continue;
            }
            if (buf[ICMP_HEADER_SIZE + 3] != packet.seq) {
                printf("Received unexpected ICMP seq: %d\n", buf[ICMP_HEADER_SIZE + 3]);
                continue;
            }

            // Print the ICMP reply
            printf("%d bytes from %s: icmp_seq=%d time=%ld ms\n", nbytes, inet_ntoa(addr.sin_addr), packet.seq, (tv.tv_sec * 1000) + (tv.tv_usec / 1000));
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}

// Usage function
void usage() {
    printf("Usage: ping <hostname> [options]\n\n");
    printf("Options:\n");
    printf("-c <count>   Number of pings to send (default: 4)\n");
    printf("-t <timeout> Timeout in milliseconds (default: 5000)\n");
    printf("-h           Print this help message\n");
}

// Main function
int main(int argc, char *argv[]) {
    // Parse the command line arguments
    int opt;
    int count = 4;
    int timeout = 5000;
    char *hostname;

    while ((opt = getopt(argc, argv, "c:t:h")) != -1) {
        switch (opt) {
            case 'c':
                count = atoi(optarg);
                break;
            case 't':
                timeout = atoi(optarg);
                break;
            case 'h':
                usage();
                return 0;
        }
    }

    if (optind >= argc) {
        usage();
        return -1;
    }

    hostname = argv[optind];

    // Perform the ping test
    if (ping_test(hostname, count, timeout) < 0) {
        return -1;
    }

    return 0;
}