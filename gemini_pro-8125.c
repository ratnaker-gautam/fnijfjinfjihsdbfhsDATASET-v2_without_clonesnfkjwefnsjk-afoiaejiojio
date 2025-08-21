//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: Cryptic
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>

#define MAX_HOPS 32
#define MAX_TTL 128

// Echo request/reply packet
struct icmp_echo_req {
    uint8_t type;      // ICMP type (8)
    uint8_t code;      // ICMP code (0)
    uint16_t checksum;  // ICMP checksum
    uint16_t identifier; // Identifier
    uint16_t sequence;  // Sequence number
    char data[1024];    // Data
};

// ICMP socket
int sockfd;

// Send ICMP echo request
int send_icmp(struct sockaddr_in *addr, int ttl) {
    struct icmp_echo_req req;

    // Fill in ICMP request
    req.type = 8;
    req.code = 0;
    req.checksum = 0;
    req.identifier = 0x1337;
    req.sequence = 0;
    memset(req.data, 0, sizeof(req.data));

    // Set socket TTL
    setsockopt(sockfd, IPPROTO_IP, IP_TTL, &ttl, sizeof(ttl));

    // Send ICMP request
    if (sendto(sockfd, &req, sizeof(req), 0, (struct sockaddr *)addr, sizeof(*addr)) < 0) {
        perror("sendto");
        return -1;
    }

    return 0;
}

// Receive ICMP echo reply
int recv_icmp(struct sockaddr_in *addr, int *ttl) {
    struct icmp_echo_req reply;
    struct sockaddr_in from;
    socklen_t fromlen = sizeof(from);

    // Receive ICMP reply
    if (recvfrom(sockfd, &reply, sizeof(reply), 0, (struct sockaddr *)&from, &fromlen) < 0) {
        perror("recvfrom");
        return -1;
    }

    // Check ICMP reply
    if (reply.type != 0) {
        fprintf(stderr, "Received ICMP error: %d\n", reply.type);
        return -1;
    }

    // Get socket TTL
    if (getsockopt(sockfd, IPPROTO_IP, IP_TTL, ttl, &fromlen) < 0) {
        perror("getsockopt");
        return -1;
    }

    // Check ICMP reply address
    if (memcmp(&from, addr, sizeof(from)) != 0) {
        fprintf(stderr, "Received ICMP reply from different address\n");
        return -1;
    }

    return 0;
}

// Trace route to host
int trace_route(char *host) {
    struct sockaddr_in addr;
    int ttl, hops;

    // Resolve host
    if (inet_pton(AF_INET, host, &addr.sin_addr) != 1) {
        fprintf(stderr, "Invalid hostname: %s\n", host);
        return -1;
    }

    // Check host address
    if (addr.sin_addr.s_addr == INADDR_ANY) {
        fprintf(stderr, "Invalid host address: %s\n", host);
        return -1;
    }

    // Create ICMP socket
    if ((sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP)) < 0) {
        perror("socket");
        return -1;
    }

    // Trace route
    for (hops = 1; hops <= MAX_HOPS; hops++) {
        printf("%2d ", hops);

        // Send ICMP echo request
        if (send_icmp(&addr, hops) < 0) {
            break;
        }

        // Receive ICMP echo reply
        if (recv_icmp(&addr, &ttl) < 0) {
            break;
        }

        // Print hop information
        printf("%s\n", inet_ntoa(addr.sin_addr));

        // Check if destination reached
        if (ttl == MAX_TTL) {
            printf("Destination reached\n");
            break;
        }
    }

    // Close ICMP socket
    close(sockfd);

    return 0;
}

// Main function
int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <host>\n", argv[0]);
        return -1;
    }

    // Trace route
    if (trace_route(argv[1]) < 0) {
        return -1;
    }

    return 0;
}