//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

// The server's IP address and port number
#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 8080

// The maximum number of bytes to receive from the server
#define MAX_BYTES 1024

// The main function
int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Couldn't create socket");
        return 1;
    }

    // Connect to the server
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    if (connect(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("Couldn't connect to server");
        close(sock);
        return 1;
    }

    // Receive data from the server
    char buffer[MAX_BYTES];
    int bytes_received = recv(sock, buffer, MAX_BYTES, 0);
    if (bytes_received < 0) {
        perror("Couldn't receive data from server");
        close(sock);
        return 1;
    }

    // Print the data received from the server
    printf("Received data from server: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}