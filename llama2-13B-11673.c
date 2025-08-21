//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

struct hostent {
    char *name;
    short int port;
};

int main() {
    int sock, client_sock;
    struct hostent *host;
    char buffer[1024];
    int num_hosts = 0;

    // Initialize the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set up the address structure
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind the socket to the address structure
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening for incoming connections...\n");

    // Scan for hosts in the range of 1024-65535
    for (int i = 1024; i < 65535; i++) {
        // Create a client socket
        client_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (client_sock < 0) {
            perror("socket creation failed");
            continue;
        }

        // Set up the address structure for the client
        struct sockaddr_in client_addr = {
            .sin_family = AF_INET,
            .sin_port = htons(i),
            .sin_addr.s_addr = INADDR_ANY
        };

        // Connect to the client
        if (connect(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
            perror("connect failed");
            close(client_sock);
            continue;
        }

        // Send a greeting to the client
        printf("Client connected from address %s port %d\n",
               inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Receive a response from the client
        recv(client_sock, buffer, 1024, 0);
        printf("Client response: %s\n", buffer);

        // Close the client socket
        close(client_sock);

        // Increment the number of hosts found
        num_hosts++;
    }

    // Print the number of hosts found
    printf("Found %d hosts\n", num_hosts);

    // Close the server socket
    close(sock);

    return 0;
}