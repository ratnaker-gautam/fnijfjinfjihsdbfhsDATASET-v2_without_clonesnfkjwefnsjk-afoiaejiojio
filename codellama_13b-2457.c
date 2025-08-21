//Code Llama-13B DATASET v1.0 Category: Network Packet Monitoring ; Style: active
/*
 *  C Network Packet Monitoring Example Program
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sockfd;
    int n;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in servaddr, cliaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    // Set up the server address
    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));

    // Listen for incoming packets
    listen(sockfd, 3);

    printf("Listening for incoming packets...\n");

    while (1) {
        // Receive the incoming packet
        n = recvfrom(sockfd, buffer, BUFFER_SIZE, 0, (struct sockaddr *)&cliaddr, sizeof(cliaddr));

        if (n < 0) {
            printf("Error receiving packet\n");
            break;
        }

        printf("Received packet from %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));
        printf("Packet contents: %s\n", buffer);
    }

    // Close the socket
    close(sockfd);

    return 0;
}