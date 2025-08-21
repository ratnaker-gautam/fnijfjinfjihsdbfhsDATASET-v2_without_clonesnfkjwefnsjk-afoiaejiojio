//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    int sockfd, port, i;
    struct sockaddr_in server_addr;
    char buffer[1024];

    if (argc < 2) {
        printf("Usage: %s <IP address or hostname>\n", argv[0]);
        return 0;
    }

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(0); // any available port
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    // Send a SYN packet to the server to initiate the connection
    send(sockfd, "SYN", 3, 0);

    // Wait for a response from the server
    recv(sockfd, buffer, 1024, 0);

    // Parse the response from the server
    port = ntohs(inet_pton(AF_INET, buffer, &server_addr.sin_port));

    // Print the open ports on the server
    printf("Open ports on %s: ", argv[1]);
    for (i = 1; i < PORT_RANGE; i++) {
        if (port == 0) {
            break;
        }

        // Send a SYN-ACK packet to the server to check if the port is open
        send(sockfd, "SYN-ACK", 4, 0);

        // Wait for a response from the server
        recv(sockfd, buffer, 1024, 0);

        // Check if the port is open
        if (ntohs(inet_pton(AF_INET, buffer, &server_addr.sin_port)) == i) {
            printf("%d ", i);
        }

        // Move on to the next port
        port = 0;
    }

    // Close the socket
    close(sockfd);

    return 0;
}