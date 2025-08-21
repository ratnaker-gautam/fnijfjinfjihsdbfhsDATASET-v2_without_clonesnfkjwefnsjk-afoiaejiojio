//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    // Check if the command-line arguments are valid
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <ip_address>\n", argv[0]);
        return 1;
    }

    char ip_address[INET_ADDRSTRLEN];
    if (inet_pton(AF_INET, argv[1], &ip_address) <= 0) {
        fprintf(stderr, "Invalid IP address format\n");
        return 1;
    }

    // Create a UDP socket
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    // Create a sockaddr_in structure
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(80); // Default HTTP port
    addr.sin_addr.s_addr = inet_addr(ip_address);

    // Send a ping request to the server
    char ping_request[MAX_BUFFER_SIZE];
    sprintf(ping_request, "GET / HTTP/1.1\r\nHost: %s\r\n\r\n", ip_address);
    if (sendto(sockfd, ping_request, strlen(ping_request), 0, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("sendto");
        return 1;
    }

    // Receive and print the response
    char response[MAX_BUFFER_SIZE];
    memset(response, 0, MAX_BUFFER_SIZE);
    int bytes_received = recvfrom(sockfd, response, MAX_BUFFER_SIZE, 0, NULL, NULL);
    if (bytes_received <= 0) {
        perror("recvfrom");
        return 1;
    }

    printf("Response from %s:\n%s\n", ip_address, response);

    // Close the socket
    close(sockfd);

    return 0;
}