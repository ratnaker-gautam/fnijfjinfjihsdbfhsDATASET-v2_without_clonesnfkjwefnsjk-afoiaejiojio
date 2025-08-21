//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock, port;
    struct sockaddr_in server_addr;
    char *ip_addr = "192.168.1.100"; // Random IP address

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set the IP address and port number randomly
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(ip_addr);
    port = rand() % PORT_RANGE + 1;
    server_addr.sin_port = htons(port);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Send a SYN packet to the server
    send(sock, "SYN", 3, 0);

    // Receive the SYN-ACK packet from the server
    char buffer[1024];
    recv(sock, buffer, 1024, 0);

    // Print the received packet
    printf("Received SYN-ACK packet: %s\n", buffer);

    // Send an ACK packet to the server
    send(sock, "ACK", 3, 0);

    // Receive the FIN-ACK packet from the server
    recv(sock, buffer, 1024, 0);

    // Print the received packet
    printf("Received FIN-ACK packet: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}