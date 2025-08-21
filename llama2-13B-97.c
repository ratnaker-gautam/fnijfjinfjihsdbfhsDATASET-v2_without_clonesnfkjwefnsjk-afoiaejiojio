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

    // Check if there are any command line arguments
    if (argc < 2) {
        printf("Usage: %s <host_ip>\n", argv[0]);
        return 1;
    }

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 2;
    }

    // Set up the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80); // default port 80
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        return 3;
    }

    // Send a SYN packet to the server to initiate the connection
    send(sock, "SYN", 3, 0);

    // Receive the server's SYN-ACK packet
    recv(sock, buffer, BUFFER_SIZE, 0);

    // Extract the server's port number from the received packet
    port = ntohs(((struct sockaddr_in *)&server_addr)->sin_port);

    // Close the connection
    close(sock);

    // Print the open ports on the target host
    printf("Ports open on %s:%d:\n", inet_ntoa(server_addr.sin_addr), port);

    // Scan the range of ports from 1 to 65535
    for (int i = 1; i <= 65535; i++) {
        // Create a new socket for each port
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("socket() failed");
            continue;
        }

        // Set up the server address structure
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(i);
        inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

        // Connect to the server
        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("connect() failed");
            close(sock);
            continue;
        }

        // Send a SYN packet to the server to initiate the connection
        send(sock, "SYN", 3, 0);

        // Receive the server's SYN-ACK packet
        recv(sock, buffer, BUFFER_SIZE, 0);

        // Extract the server's port number from the received packet
        port = ntohs(((struct sockaddr_in *)&server_addr)->sin_port);

        // Close the connection
        close(sock);

        // Print the open port
        printf("%d ", port);
    }

    return 0;
}