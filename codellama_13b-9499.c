//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: scientific
/*
 * A unique C Socket programming example program in a scientific style
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 1234
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up address structure
    struct sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_port = htons(PORT);
    address.sin_addr.s_addr = INADDR_ANY;

    // Bind the socket to the address
    if (bind(sock, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    struct sockaddr_in client_address;
    socklen_t client_len = sizeof(client_address);
    int client_sock = accept(sock, (struct sockaddr *)&client_address, &client_len);
    if (client_sock < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Create a buffer for receiving data
    char buffer[BUFFER_SIZE];

    // Receive data from the client
    int bytes_received = recv(client_sock, buffer, BUFFER_SIZE, 0);
    if (bytes_received < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Print the received data
    printf("Received data: %s\n", buffer);

    // Send a response back to the client
    char response[] = "Thank you for connecting!";
    if (send(client_sock, response, strlen(response), 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Close the socket
    close(sock);

    return 0;
}