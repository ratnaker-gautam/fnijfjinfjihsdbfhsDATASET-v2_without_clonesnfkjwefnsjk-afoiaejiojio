//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, port;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Check if the user provided any arguments
    if (argc < 2) {
        printf("Usage: %s <IP_ADDRESS>\n", argv[0]);
        return 1;
    }

    // Parse the IP address provided by the user
    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) <= 0) {
        perror("inet_pton() failed");
        return 2;
    }

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 3;
    }

    // Set up the server address
    server_addr.sin_port = htons(8080); // Replace with the port number you want to scan
    server_addr.sin_family = AF_INET;

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        return 4;
    }

    // Send a SYN packet to the server to initiate the connection
    send(sock, "SYN", 3, 0);

    // Receive the response from the server
    recv(sock, buffer, BUFFER_SIZE, 0);

    // Check if the server responded with a SYN-ACK packet
    if (buffer[0] != 'S' || buffer[1] != 'Y' || buffer[2] != 'N' || buffer[3] != 'A' || buffer[4] != 'K') {
        printf("Server did not respond with SYN-ACK packet\n");
        return 5;
    }

    // Send an ACK packet to the server to complete the connection
    send(sock, "ACK", 3, 0);

    // Receive the final response from the server
    recv(sock, buffer, BUFFER_SIZE, 0);

    // Print the port number if the connection was successful
    if (buffer[0] == 'C' && buffer[1] == 'O' && buffer[2] == 'N') {
        port = ntohs(server_addr.sin_port);
        printf("Port %d is open\n", port);
    } else {
        printf("Connection failed\n");
    }

    // Close the socket
    close(sock);

    return 0;
}