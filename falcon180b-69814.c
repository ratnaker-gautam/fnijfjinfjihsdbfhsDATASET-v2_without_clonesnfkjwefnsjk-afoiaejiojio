//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUF_SIZE 1024

// Function to print error message and exit
void error(char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char **argv) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        exit(1);
    }

    // Convert IP address string to binary representation
    char *ip = argv[1];
    struct in_addr inet_addr;
    if (inet_pton(AF_INET, ip, &inet_addr) <= 0) {
        error("Invalid IP address");
    }

    // Create socket
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        error("socket");
    }

    // Set up scan options
    struct addrinfo hints, *result = NULL;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;
    hints.ai_protocol = IPPROTO_ICMP;
    hints.ai_flags = AI_NUMERICHOST;

    if (getaddrinfo(ip, NULL, &hints, &result)!= 0) {
        error("getaddrinfo");
    }

    // Send ICMP echo request to each IP address in the network
    for (struct addrinfo *addr = result; addr!= NULL; addr = addr->ai_next) {
        struct sockaddr_in *sin = (struct sockaddr_in *) addr->ai_addr;
        int addrlen = sizeof(struct sockaddr_in);

        // Send ICMP echo request
        if (sendto(sock, "Hello, world!", strlen("Hello, world!"), 0, (struct sockaddr *) sin, addrlen) == -1) {
            error("sendto");
        }

        // Receive ICMP echo reply
        char buf[BUF_SIZE];
        int len = recvfrom(sock, buf, BUF_SIZE, 0, (struct sockaddr *) sin, &addrlen);
        if (len == -1) {
            error("recvfrom");
        }

        // Print received data
        buf[len] = '\0';
        printf("Received response from %s: %s\n", inet_ntoa(sin->sin_addr), buf);
    }

    // Close socket
    close(sock);
    return 0;
}