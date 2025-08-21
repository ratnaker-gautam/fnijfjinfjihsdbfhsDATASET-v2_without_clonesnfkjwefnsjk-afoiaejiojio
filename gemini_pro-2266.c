//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_START 1
#define PORT_END 65535

// Function to scan a single port
int scan_port(char *ip, int port) {
    int sockfd;
    struct sockaddr_in serv_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        return -1;
    }

    // Set the socket options
    int optval = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &optval, sizeof(optval)) < 0) {
        perror("Error setting socket options");
        close(sockfd);
        return -1;
    }

    // Set the server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(ip);
    serv_addr.sin_port = htons(port);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        close(sockfd);
        return -1;
    }

    // Close the socket
    close(sockfd);

    return 0;
}

// Function to scan a range of ports
int scan_ports(char *ip, int start, int end) {
    int i;

    for (i = start; i <= end; i++) {
        if (scan_port(ip, i) == 0) {
            printf("Port %d is open\n", i);
        }
    }

    return 0;
}

// Main function
int main(int argc, char **argv) {

    if(argc < 2) {
        printf("Usage: %s <ip address>\n", argv[0]);
        return 0;
    }

    char *ip = argv[1];
    int start = PORT_START;
    int end = PORT_END;
    scan_ports(ip, start, end);
    return 0;
}