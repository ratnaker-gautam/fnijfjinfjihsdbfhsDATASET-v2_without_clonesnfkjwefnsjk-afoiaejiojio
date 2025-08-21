//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

struct port_info {
    int port;
    char *host;
};

int main(void) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[1024];
    struct port_info ports[PORT_RANGE];
    int i, j;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }

    // loop through the range of ports
    for (i = 0; i < PORT_RANGE; i++) {
        // Create a new socket for the client
        client_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (client_sock < 0) {
            perror("Socket creation failed");
            exit(1);
        }

        // Set up the client address
        client_addr.sin_family = AF_INET;
        client_addr.sin_addr.s_addr = INADDR_ANY;
        client_addr.sin_port = htons(i + 1);

        // Connect the client to the server
        if (connect(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
            perror("Connection failed");
            exit(1);
        }

        // Receive data from the client
        recv(client_sock, buffer, 1024, 0);

        // Print the received data and the client's address
        printf("Received message from %s:%d: %s\n",
               inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port), buffer);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}