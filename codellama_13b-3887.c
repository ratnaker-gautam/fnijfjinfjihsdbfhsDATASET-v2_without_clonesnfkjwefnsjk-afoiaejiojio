//Code Llama-13B DATASET v1.0 Category: Network Packet Monitoring ; Style: Ken Thompson
// A unique C Network Packet Monitoring example program in a Ken Thompson style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    int sock, n;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t len;
    char buffer[1024];

    // Create a UDP socket
    if ((sock = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address and bind to the port
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(1234);
    if (bind(sock, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Set up the client address
    len = sizeof(cliaddr);

    while (1) {
        // Receive a packet from the network
        n = recvfrom(sock, buffer, 1024, 0, (struct sockaddr *)&cliaddr, &len);
        if (n < 0) {
            perror("recvfrom failed");
            exit(EXIT_FAILURE);
        }

        // Print the client address and packet contents
        printf("Received packet from %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));
        printf("Packet contents: %s\n", buffer);
    }

    close(sock);
    return 0;
}