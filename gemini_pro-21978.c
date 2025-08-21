//GEMINI-pro DATASET v1.0 Category: Network Ping Test ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/time.h>

// A colorful and cheerful ping test program!
int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <hostname>\n", argv[0]);
        return 1;
    }

    // Get the hostname and IP address
    char *hostname = argv[1];
    struct in_addr addr;
    if (inet_aton(hostname, &addr) == 0) {
        printf("Invalid hostname '%s'\n", hostname);
        return 1;
    }

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    // Set the socket timeout
    struct timeval timeout;
    timeout.tv_sec = 1;
    timeout.tv_usec = 0;
    if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0) {
        perror("setsockopt");
        return 1;
    }

    // Send a ping packet
    char packet[64];
    memset(packet, 0, sizeof(packet));
    packet[0] = 0x08; // ICMP echo request
    packet[1] = 0x00; // Code
    packet[2] = 0x00; // Checksum
    packet[3] = 0x00; // Identifier
    packet[4] = 0x00; // Sequence number
    struct sockaddr_in dest_addr;
    memset(&dest_addr, 0, sizeof(dest_addr));
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_addr = addr;
    dest_addr.sin_port = htons(33434); // Arbitrary port
    if (sendto(sockfd, packet, sizeof(packet), 0, (struct sockaddr *)&dest_addr, sizeof(dest_addr)) < 0) {
        perror("sendto");
        return 1;
    }

    // Receive a ping response
    char recvbuf[64];
    socklen_t recvlen = sizeof(recvbuf);
    struct sockaddr_in src_addr;
    memset(&src_addr, 0, sizeof(src_addr));
    recvlen = sizeof(src_addr);
    if (recvfrom(sockfd, recvbuf, sizeof(recvbuf), 0, (struct sockaddr *)&src_addr, &recvlen) < 0) {
        printf("No response received\n");
        return 1;
    }

    // Check the response
    if (recvbuf[0] != 0x00 || recvbuf[1] != 0x00) {
        printf("Invalid response received\n");
        return 1;
    }

    // Print the response
    printf("Response received from %s: icmp_seq=%d\n", inet_ntoa(src_addr.sin_addr), recvbuf[4]);

    // Close the socket
    close(sockfd);

    return 0;
}