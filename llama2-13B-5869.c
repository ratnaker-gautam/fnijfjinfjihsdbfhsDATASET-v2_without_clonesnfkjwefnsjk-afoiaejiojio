//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_HOSTNAME_LEN 50

int main() {
    int sock, port, i;
    struct sockaddr_in server_addr;
    char hostname[MAX_HOSTNAME_LEN];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(0);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, PORT_RANGE) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    printf("Waiting for incoming connections...\n");
    port = accept(sock, NULL, NULL);
    if (port < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Print the client's IP address and port
    printf("Client IP: %s, Port: %d\n", inet_ntoa(server_addr.sin_addr), ntohs(port));

    // Send a hello message to the client
    send(sock, "Hello, client!", 13, 0);

    // Receive data from the client and print it
    char buffer[1024];
    recv(sock, buffer, 1024, 0);
    printf("Client message: %s\n", buffer);

    // Send a response message to the client
    char response[] = "Hello, client! This is the server's response.";
    send(sock, response, strlen(response), 0);

    // Close the socket
    close(sock);

    return 0;
}