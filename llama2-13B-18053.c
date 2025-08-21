//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_HOSTNAME_LEN 100

struct host_info {
    int port;
    char hostname[MAX_HOSTNAME_LEN];
};

int main(void) {
    int sock, client_sock;
    struct host_info host_info;
    char buffer[1024];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the address structure
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(1234),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", server_addr.sin_port);

    while (1) {
        // Accept an incoming connection
        if ((client_sock = accept(sock, NULL, NULL)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Read the client's hostname and port number
        read(client_sock, buffer, 1024);
        host_info.port = atoi(buffer);
        strcpy(host_info.hostname, buffer);

        // Print the hostname and port number
        printf("Client connected from %s on port %d\n", host_info.hostname, host_info.port);

        // Close the socket
        close(client_sock);
    }

    return 0;
}